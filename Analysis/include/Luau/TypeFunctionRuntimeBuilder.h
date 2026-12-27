// This file is part of the Luau programming language and is licensed under MIT License; see LICENSE.txt for details
#pragma once

#include "Luau/TypeFunction.h"
#include "Luau/TypeFunctionError.h"

namespace Luau
{

struct TypeFunctionContext;

using TypeFunctionKind = Variant<TypeFunctionTypeId, TypeFunctionTypePackId>;

template<typename T>
const T* get(const TypeFunctionKind& tfkind)
{
    return get_if<T>(&tfkind);
}

struct TypeFunctionRuntimeBuilderState
{
    NotNull<TypeFunctionContext> ctx;

    // List of errors that occur during serialization/deserialization
    // At every iteration of serialization/deserialization, if this list.size() != 0, we halt the process
    std::vector<std::string> errors_DEPRECATED{};

    std::vector<TypeFunctionError> errors{};

    TypeFunctionRuntimeBuilderState(NotNull<TypeFunctionContext> ctx)
        : ctx(ctx)
    {
    }
};

// clip with LuauTypeFunctionSerializerFreeRuntime
TypeFunctionTypeId serialize_DEPRECATED(TypeId ty, TypeFunctionRuntimeBuilderState* state);
TypeFunctionTypePackId serialize_DEPRECATED(TypePackId tp, TypeFunctionRuntimeBuilderState* state);

// clip with LuauTypeFunctionSerializerFreeRuntime
TypeId deserialize_DEPRECATED(TypeFunctionTypeId ty, TypeFunctionRuntimeBuilderState* state);
TypePackId deserialize_DEPRECATED(TypeFunctionTypePackId tp, TypeFunctionRuntimeBuilderState* state);

} // namespace Luau
