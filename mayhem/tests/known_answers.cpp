// Known-answer tests for the value parsers the fuzz targets reach (date/time and
// spatial), complementing upstream's test/test_lgraph_date_time.cpp and
// test/test_bolt_hydrator.cpp. Expected values are fixed constants.
#include <string>
#include "gtest/gtest.h"
#include "lgraph/lgraph_date_time.h"
#include "lgraph/lgraph_spatial.h"

using namespace lgraph_api;

TEST(MayhemKnownAnswers, Date) {
    EXPECT_EQ(Date("1970-01-01").DaysSinceEpoch(), 0);
    EXPECT_EQ(Date("2020-02-29").DaysSinceEpoch(), 18321);
    EXPECT_EQ(Date("0000-01-01").DaysSinceEpoch(), MinDaysSinceEpochForDate());
    EXPECT_EQ(Date("9999-12-31").DaysSinceEpoch(), MaxDaysSinceEpochForDate());
    EXPECT_EQ(Date(18321).ToString(), "2020-02-29");
    Date d;
    EXPECT_FALSE(Date::Parse("not a date", d));
    EXPECT_TRUE(Date::Parse("1999-12-31", d));
    EXPECT_EQ(d.ToString(), "1999-12-31");
    EXPECT_ANY_THROW(Date("2020-13-01"));
}

TEST(MayhemKnownAnswers, DateTime) {
    EXPECT_EQ(DateTime("1970-01-01 00:00:01").MicroSecondsSinceEpoch(), 1000000);
    EXPECT_EQ(DateTime("2001-09-09 01:46:40").MicroSecondsSinceEpoch(), 1000000000000000LL);
    EXPECT_EQ(DateTime(int64_t(1000000000000000LL)).ToString(), "2001-09-09 01:46:40");
    DateTime dt;
    EXPECT_TRUE(DateTime::Parse("2020-02-29 23:59:59", dt));
    EXPECT_EQ(static_cast<Date>(dt).ToString(), "2020-02-29");
    EXPECT_FALSE(DateTime::Parse("2020-02-29 24:00:00", dt));
    EXPECT_ANY_THROW(DateTime("garbage"));
}

TEST(MayhemKnownAnswers, Spatial) {
    const std::string pt = "0101000020E6100000000000000000F03F0000000000000040";
    EXPECT_EQ(ExtractType(pt), SpatialType::POINT);
    EXPECT_EQ(ExtractSRID(pt), SRID::WGS84);
    EXPECT_TRUE(TryDecodeEWKB(pt, SpatialType::POINT));
    EXPECT_FALSE(TryDecodeEWKB(pt, SpatialType::POLYGON));
    Spatial<Wgs84> s(pt);
    EXPECT_EQ(s.AsEWKT(), "SRID=4326;POINT(1 2)");
    std::string wkt = "LINESTRING(0 0,1 1,2 3)";
    Spatial<Cartesian> l(SRID::CARTESIAN, SpatialType::LINESTRING, 1, wkt);
    EXPECT_EQ(l.AsEWKT(), "SRID=7203;LINESTRING(0 0,1 1,2 3)");
    EXPECT_EQ(Spatial<Cartesian>(l.AsEWKB()).AsEWKT(), l.AsEWKT());
}
