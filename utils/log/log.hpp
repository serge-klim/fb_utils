#pragma once

#include <boost/type_index.hpp>
#include <format>
#include <utility>
#include <string>
#include <type_traits>



namespace utils { inline namespace v1 { namespace logging {

enum class log_level {
   emergency,
   alert,
   critical,
   error,
   warning,
//   notice,
   info,
   debug,
   trace
};

template <typename T, log_level MaxLogLevel = log_level::trace>
struct adapter : T {
   using T::T;

   template <typename... Args>
   void trace(std::format_string<Args...>&& fmt, Args&&... args) { dispatch<log_level::trace>(std::forward<std::format_string<Args...>>(fmt), std::forward<Args>(args)...); }
   template <typename... Args>
   void debug(std::format_string<Args...>&& fmt, Args&&... args) { dispatch<log_level::debug>(std::forward<std::format_string<Args...>>(fmt), std::forward<Args>(args)...); }
   template <typename... Args>
   void info(std::format_string<Args...>&& fmt, Args&&... args) { dispatch<log_level::info>(std::forward<std::format_string<Args...>>(fmt), std::forward<Args>(args)...); }
   template <typename... Args>
   void warn(std::format_string<Args...>&& fmt, Args&&... args) { dispatch<log_level::warning>(std::forward<std::format_string<Args...>>(fmt), std::forward<Args>(args)...); }
   template <typename... Args>
   void error(std::format_string<Args...>&& fmt, Args&&... args) { dispatch<log_level::error>(std::forward<std::format_string<Args...>>(fmt), std::forward<Args>(args)...); }
   template <typename... Args>
   void critical(std::format_string<Args...>&& fmt, Args&&... args) { dispatch<log_level::critical>(std::forward<std::format_string<Args...>>(fmt), std::forward<Args>(args)...); }

   template <typename... Args>
   void alert(std::format_string<Args...>&& fmt, Args&&... args) { dispatch<log_level::alert>(std::forward<std::format_string<Args...>>(fmt), std::forward<Args>(args)...); }
   template <typename... Args>
   void emergency(std::format_string<Args...>&& fmt, Args&&... args) { dispatch<log_level::emergency>(std::forward<std::format_string<Args...>>(fmt), std::forward<Args>(args)...); }

 private:
   template <log_level LogLevel, typename... Args>
   void dispatch(std::format_string<Args...>&& fmt, Args&&... args) {
      if constexpr (LogLevel <= MaxLogLevel)
         T::template log<LogLevel>(std::forward<std::format_string<Args...>>(fmt), std::forward<Args>(args)...);
   }
};

struct null_logger {
   null_logger() = default;
   template <typename... Args>
   constexpr null_logger(Args&&...) noexcept {}
   template <typename... Args>
   constexpr void log(Args&&...) const noexcept {}
   template <typename... Args>
   constexpr void trace(Args&&...) const noexcept {}
   template <typename... Args>
   constexpr void debug(Args&&...) const noexcept {}
   template <typename... Args>
   constexpr void info(Args&&...) const noexcept {}
   template <typename... Args>
   constexpr void warn(Args&&...) const noexcept {}
   template <typename... Args>
   constexpr void error(Args&&...) const noexcept {}
   template <typename... Args>
   constexpr void critical(Args&&...) const noexcept {}
   template <typename... Args>
   constexpr void alert(Args&&...) const noexcept {}
   template <typename... Args>
   constexpr void emergency(Args&&...) const noexcept {}
};

template <typename T, typename Enable = std::true_type>
struct traits {
   using type = null_logger;
};

template <typename T>
using logger_t = typename traits<T>::type;

 template<typename T>
[[nodiscard]] inline std::string logger_name() { 
    auto full_name =  boost::typeindex::type_id<T>().pretty_name(); 
    auto n = full_name.find_last_of(" :");
    return n == std::string::npos || ++n == full_name.size()  ? full_name : full_name.substr(n);
 }

template<typename L, typename A, typename V>
[[nodiscard]] constexpr std::type_identity<void> add_scoped_attribute(L&&, A&&, V&&) noexcept {
   return {};
}

} // namespace logging

template <typename T>
[[nodiscard]] logging::logger_t<T>& logger() {
   static auto res = logging::logger_t<T>{/*logger_name<T>()*/};
   return res;
}

}} // namespace utils::v1

