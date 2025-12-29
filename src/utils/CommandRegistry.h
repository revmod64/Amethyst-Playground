#pragma once

#include <string>
#include <vector>
#include <utility>
#include <cstdint>

namespace Bedrock {
    //template <typename T>
    using typeid_t = uint16_t;
}

class CommandOrigin {}; 

class CommandRegistry {
public:
    struct ParseToken {}; 

    int64_t addEnumValuesInternal(
        int64_t* returnStorage,
        const std::string& name,
        const std::vector<std::pair<std::string, uint64_t>>& strings,
        Bedrock::typeid_t* type,
        bool (CommandRegistry::*parse)(
            void*,
            const ParseToken&,
            const CommandOrigin&,
            int,
            std::string&,
            std::vector<std::string>&
        ) const
    );

};
