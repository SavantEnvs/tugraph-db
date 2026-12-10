// Fuzzes TuGraph's spatial value decoders (src/core/lgraph_spatial.cpp).
// Byte 0 selects the path:
//   even: the input is an EWKB hex string, validated the way a SPATIAL field value is
//         (ParseStringIntoStorageType<SPATIAL> in src/core/field_data_helper.h:
//         ExtractType + TryDecodeEWKB), then decoded with the Spatial(ewkb)
//         constructor and printed (AsEWKT / ToString), as a read of the field does.
//   odd:  the input is WKT text for Spatial(srid, type, 1 /* WKT */, content); bits
//         1-2 pick the type and bit 3 the SRID.
#include <cstddef>
#include <cstdint>
#include <exception>
#include <string>

#include "lgraph/lgraph_spatial.h"

using namespace lgraph_api;

template <typename T>
static void FromEwkb(const std::string& s) {
    Spatial<T> sp(s);
    (void)sp.AsEWKT();
    (void)sp.ToString();
    (void)sp.AsEWKB();
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
    if (size < 1) return -1;
    uint8_t sel = data[0];
    std::string s(reinterpret_cast<const char*>(data + 1), size - 1);
    try {
        if ((sel & 1) == 0) {
            SpatialType t = ExtractType(s);
            if (!TryDecodeEWKB(s, t)) return 0;
            SRID srid = ExtractSRID(s);
            if (srid == SRID::WGS84) {
                FromEwkb<Wgs84>(s);
            } else if (srid == SRID::CARTESIAN) {
                FromEwkb<Cartesian>(s);
            }
        } else {
            SpatialType t = static_cast<SpatialType>(1 + ((sel >> 1) & 3) % 3);
            if (sel & 8) {
                Spatial<Cartesian> sp(SRID::CARTESIAN, t, 1, s);
                (void)sp.AsEWKB();
                (void)sp.ToString();
            } else {
                Spatial<Wgs84> sp(SRID::WGS84, t, 1, s);
                (void)sp.AsEWKB();
                (void)sp.ToString();
            }
        }
    } catch (const std::exception&) {
    }
    return 0;
}
