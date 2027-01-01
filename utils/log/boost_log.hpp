#pragma once

#include "log.hpp"
#include <boost/log/trivial.hpp>
#include <boost/log/common.hpp>
#include <boost/log/expressions/keyword.hpp>

#include <format>
#include <utility>
#include <type_traits>

namespace utils { inline namespace v1 { namespace logging {

[[nodiscard]] inline constexpr boost::log::trivial::severity_level boost_trivial_severity_level(utils::logging::log_level log_level) {
   switch (log_level) {
      case utils::logging::log_level::emergency: [[fallthrough]];
      case utils::logging::log_level::alert: [[fallthrough]];
      case utils::logging::log_level::critical: return boost::log::trivial::fatal;
      case utils::logging::log_level::error: return boost::log::trivial::error;
      case utils::logging::log_level::warning: return boost::log::trivial::warning;
      //case utils::logging::log_level::notice: [[fallthrough]];
      case utils::logging::log_level::info: return boost::log::trivial::info;
      case utils::logging::log_level::debug: return boost::log::trivial::debug;
      case utils::logging::log_level::trace: return boost::log::trivial::trace;
   }
   return boost::log::trivial::info;
}

template <typename Tag, typename LoggerType>
struct boost_logger_factory {
   LoggerType operator()() const {
      return LoggerType{boost::log::keywords::channel = logger_name<Tag>()};
   }
};

template <typename Tag, typename LoggerType>
struct boost_logger_impl {
   using logger_type = LoggerType;
   enum registration_line_t { registration_line = __LINE__ };
   static const char* registration_file() { return __FILE__; }
   static logger_type construct_logger() {
      return boost_logger_factory<Tag, logger_type>{}();
   }
   auto& get() {
      return ::boost::log::sources::aux::logger_singleton<boost_logger_impl<Tag, LoggerType>>::get();
   }
   template <utils::logging::log_level LogLevel, typename... Args>
   void log(std::format_string<Args...>&& fmt, Args&&... args) {
      auto& logger = get()/*::boost::log::sources::aux::logger_singleton<boost_logger_impl<Tag, LoggerType>>::get()*/;
      ::boost::log::record rec_var = logger.open_record(::boost::log::keywords::severity = boost_trivial_severity_level(LogLevel));
      while (!!rec_var) {
         auto pump = ::boost::log::aux::make_record_pump(logger, rec_var);
         if constexpr (std::is_same_v<typename logger_type::char_type, char>) {
            //auto& to = *pump.stream().rdbuf()->storage();
            //std::format_to(std::back_inserter(to), std::forward<std::format_string<Args...>>(fmt), std::forward<Args>(args)...);
            auto to = std::ostreambuf_iterator<char>{pump.stream().rdbuf()};
            std::format_to(std::move(to), std::forward<std::format_string<Args...>>(fmt), std::forward<Args>(args)...);
         } else
            pump.stream() << std::format(std::forward<std::format_string<Args...>>(fmt), std::forward<Args>(args)...);
      }
   }
};

template <typename Tag, typename LoggerType, log_level MaxLogLevel = log_level::trace>
using boost_logger = ::utils::logging::adapter<boost_logger_impl<Tag, LoggerType>, MaxLogLevel>;

template <typename Tag, typename LoggerType, log_level MaxLogLevel, typename Name, typename Value>
[[nodiscard]] auto add_scoped_attribute(boost_logger<Tag, LoggerType, MaxLogLevel>& logger,
                                                                  /*::boost::log::attribute_name const*/ Name&& name, Value&& attr) {
   return ::boost::log::add_scoped_logger_attribute(
       logger.get(),
       std::forward<Name>(name),
       ::boost::log::attributes::make_constant(std::forward<Value>(attr)));
}

} // namespace logging
}} // namespace utils::v1
