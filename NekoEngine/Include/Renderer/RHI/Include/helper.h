#pragma once
#include <assert.h>
#include <type_traits>

namespace RHI
{
	namespace Helper
	{
        template <typename To, typename From>
        inline To* As(From* p)
        {
            static_assert(std::is_base_of_v<From, To>, "To must derive from From");
            assert(p == nullptr || dynamic_cast<To*>(p) != nullptr);
            return static_cast<To*>(p);
        }

        template <typename To, typename From>
        inline const To* As(const From* p)
        {
            static_assert(std::is_base_of_v<From, To>, "To must derive from From");
            assert(p == nullptr || dynamic_cast<const To*>(p) != nullptr);
            return static_cast<const To*>(p);
        }
	}
}