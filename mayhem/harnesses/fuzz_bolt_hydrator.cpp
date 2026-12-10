// Fuzzes the client-side Bolt response decoder bolt::Hydrator::Hydrate
// (src/bolt/hydrator.cpp): SUCCESS/FAILURE/RECORD messages, nodes, relationships,
// paths, points, temporal structs, routing tables, plans and profiles. This is
// what lgraph_cli and the Bolt client code run on bytes received from a server.
// The first input byte picks UseUtc (a per-Hydrator setting, reset per input).
#include <cstddef>
#include <cstdint>
#include <exception>
#include <string_view>

#include "bolt/hydrator.h"
#include "bolt/pack.h"
#include "bolt/graph.h"
#include "bolt/path.h"
#include "bolt/spatial.h"
#include "bolt/temporal.h"
#include "bolt/to_string.h"

extern "C" int LLVMFuzzerInitialize(int*, char***) {
    bolt::MarkersInit();
    return 0;
}

extern "C" int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size) {
    if (size < 1) return -1;
    bolt::Hydrator h;
    h.UseUtc(data[0] & 1);
    try {
        auto ret = h.Hydrate(std::string_view(reinterpret_cast<const char*>(data + 1), size - 1));
        if (!ret.second) {
            std::string s = bolt::Print(ret.first);
            (void)s;
        }
    } catch (const std::exception&) {
    }
    return 0;
}
