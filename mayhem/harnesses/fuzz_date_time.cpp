// Fuzzes TuGraph's date/time value parsers (src/core/lgraph_date_time.cpp): the
// strings a client sends as DATE / DATETIME values in queries, import files and
// REST/RPC field values. Parses the input with Date::Parse / DateTime::Parse and
// the throwing string constructors, then round-trips accepted values through
// ToString.
#include <cstddef>
#include <cstdint>
#include <exception>
#include <string>

#include "lgraph/lgraph_date_time.h"

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
    using namespace lgraph_api;
    std::string s(reinterpret_cast<const char*>(data), size);
    Date d;
    if (Date::Parse(s, d)) {
        std::string r = d.ToString();
        Date d2;
        Date::Parse(r, d2);
        (void)static_cast<int32_t>(d2);
        (void)static_cast<DateTime>(d);
    }
    DateTime dt;
    if (DateTime::Parse(s, dt)) {
        std::string r = dt.ToString();
        DateTime dt2;
        DateTime::Parse(r, dt2);
        (void)static_cast<int64_t>(dt2);
        (void)static_cast<Date>(dt);
    }
    Date pd;
    Date::Parse(s.data(), s.data() + s.size(), pd);
    DateTime pdt;
    DateTime::Parse(s.data(), s.data() + s.size(), pdt);
    try {
        Date c(s);
        (void)c.ToString();
    } catch (const std::exception&) {
    }
    try {
        DateTime c(s);
        (void)c.ToString();
    } catch (const std::exception&) {
    }
    return 0;
}
