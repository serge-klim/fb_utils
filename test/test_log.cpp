#include "test.hpp"
#include "utils/log/log.hpp"
#include "utils/log/boost_log.hpp"

#include <boost/log/trivial.hpp>
#include <boost/log/sources/severity_logger.hpp>

#include <format>
#include <string>

namespace {

using utils::logging::log_level;

int level(log_level log_level_value) {
   return static_cast<int>(log_level_value);
}

struct probe_tag {};

// records the log level each call has been dispatched with
struct probe_impl {
   inline static log_level last{};
   inline static int calls = 0;

   template <log_level LogLevel, typename... Args>
   void log(std::format_string<Args...> fmt, Args&&... args) {
      last = LogLevel;
      ++calls;
      // formatting is what the real loggers do, exercise it too
      static_cast<void>(std::format(fmt, std::forward<Args>(args)...));
   }
};

struct unregistered_tag {};

using severity_logger_type = boost::log::sources::severity_logger_mt<boost::log::trivial::severity_level>;
struct boost_tag {};
using boost_logger_type = utils::logging::boost_logger<boost_tag, severity_logger_type>;

} // namespace

namespace utils { inline namespace v1 { namespace logging {

template <> struct traits<probe_tag> {
   using type = adapter<probe_impl>;
};

}}} // namespace utils::v1::logging

BOOST_AUTO_TEST_SUITE(log_test_suite)

BOOST_AUTO_TEST_CASE(every_method_maps_to_its_own_level)
{
   auto& logger = utils::logger<probe_tag>();
   logger.trace("a");
   BOOST_CHECK_EQUAL(probe_impl::calls, 1);
   BOOST_CHECK(probe_impl::last == log_level::trace);
   logger.debug("b");
   BOOST_CHECK_EQUAL(probe_impl::calls, 2);
   BOOST_CHECK(probe_impl::last == log_level::debug);
   logger.info("c");
   BOOST_CHECK_EQUAL(probe_impl::calls, 3);
   BOOST_CHECK(probe_impl::last == log_level::info);
   logger.warn("d");
   BOOST_CHECK_EQUAL(probe_impl::calls, 4);
   BOOST_CHECK(probe_impl::last == log_level::warning);
   logger.error("e");
   BOOST_CHECK_EQUAL(probe_impl::calls, 5);
   BOOST_CHECK(probe_impl::last == log_level::error);
   logger.critical("f");
   BOOST_CHECK_EQUAL(probe_impl::calls, 6);
   BOOST_CHECK(probe_impl::last == log_level::critical);
   logger.alert("g");
   BOOST_CHECK_EQUAL(probe_impl::calls, 7);
   BOOST_CHECK(probe_impl::last == log_level::alert);
   logger.emergency("h");
   BOOST_CHECK_EQUAL(probe_impl::calls, 8);
   BOOST_CHECK(probe_impl::last == log_level::emergency);
}

BOOST_AUTO_TEST_CASE(max_log_level_filters_out_less_severe_calls)
{
   utils::logging::adapter<probe_impl, log_level::warning> logger;

   probe_impl::calls = 0;
   logger.emergency("kept");
   logger.alert("kept");
   logger.critical("kept");
   logger.error("kept");
   logger.warn("kept");
   BOOST_CHECK_EQUAL(probe_impl::calls, 5);

   logger.info("dropped");
   logger.debug("dropped");
   logger.trace("dropped");
   BOOST_CHECK_EQUAL(probe_impl::calls, 5);
}

// the logger of a type without traits<> specialization must expose the very
// same interface as a configured one
BOOST_AUTO_TEST_CASE(default_logger_accepts_every_level)
{
   auto& logger = utils::logger<unregistered_tag>();
   logger.trace("{}", 1);
   logger.debug("{}", 2);
   logger.info("{} {}", 3, 4);
   logger.warn("{}", 5);
   logger.error("{}", 6);
   logger.critical("{}", 7);
   logger.alert("{}", 8);
   logger.emergency("{}", 9);
   BOOST_CHECK(true);
}

BOOST_AUTO_TEST_CASE(boost_severity_mapping)
{
   using boost::log::trivial::severity_level;

   BOOST_CHECK_EQUAL(utils::logging::boost_trivial_severity_level(log_level::emergency), severity_level::fatal);
   BOOST_CHECK_EQUAL(utils::logging::boost_trivial_severity_level(log_level::alert), severity_level::fatal);
   BOOST_CHECK_EQUAL(utils::logging::boost_trivial_severity_level(log_level::critical), severity_level::fatal);
   BOOST_CHECK_EQUAL(utils::logging::boost_trivial_severity_level(log_level::error), severity_level::error);
   BOOST_CHECK_EQUAL(utils::logging::boost_trivial_severity_level(log_level::warning), severity_level::warning);
  // BOOST_CHECK_EQUAL(utils::logging::boost_trivial_severity_level(log_level::notice), severity_level::warning);
   BOOST_CHECK_EQUAL(utils::logging::boost_trivial_severity_level(log_level::info), severity_level::info);
   BOOST_CHECK_EQUAL(utils::logging::boost_trivial_severity_level(log_level::debug), severity_level::debug);
   BOOST_CHECK_EQUAL(utils::logging::boost_trivial_severity_level(log_level::trace), severity_level::trace);
}

BOOST_AUTO_TEST_CASE(boost_logger_logs_at_every_level)
{
   boost_logger_type logger;
   logger.trace("trace {}", 1);
   logger.debug("debug {}", 2);
   logger.info("info {}", 3);
   logger.warn("warn {}", 4);
   logger.error("error {}", 5);
   logger.critical("critical {}", 6);
   logger.alert("alert {}", 7);
   logger.emergency("emergency {}", 8);

   {
      // the guard is move only and removes the attribute once it dies
      auto scoped = utils::logging::add_scoped_attribute(logger, "request_id", 42);
      logger.info("inside the scoped attribute {}", 9);
   }
   logger.info("after the scoped attribute {}", 10);
   BOOST_CHECK(true);
}

BOOST_AUTO_TEST_SUITE_END()
