// Fuzzes the server-side decoding of one Bolt client message, exactly as
// bolt::BoltConnection::ReadChunkSizeDone (src/bolt/connection.cpp) does with the
// de-chunked bytes a client sends before (and after) authentication:
// Unpacker::Reset/Next/Len/StructTag, then bolt::ServerHydrator per field, then the
// debug Print of the fields. The server catches std::exception and closes the
// connection, so the harness does the same.
#include <any>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <string_view>
#include <vector>

#include "bolt/hydrator.h"
#include "bolt/messages.h"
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
    // connection.cpp only decodes a non-empty chunk.
    if (size == 0) return -1;
    bolt::Unpacker unpacker;
    unpacker.Reset(std::string_view(reinterpret_cast<const char*>(data), size));
    unpacker.Next();
    auto len = unpacker.Len();
    auto tag = static_cast<bolt::BoltMsg>(unpacker.StructTag());
    std::vector<std::any> fields;
    try {
        for (uint32_t i = 0; i < len; i++) {
            unpacker.Next();
            fields.push_back(bolt::ServerHydrator(unpacker));
        }
        std::string s = bolt::ToString(tag);
        s += bolt::Print(fields).substr(0, 1024);
        (void)s;
    } catch (const std::exception&) {
    }
    return 0;
}
