#pragma once

namespace RHI
{
    class IDevice;

    class IFence
    {
        public:

            virtual ~IFence()           = default;
            virtual void WaitForFence() = 0;
            virtual void ResetFence()   = 0;
    };
} // namespace RHI
