#pragma once

#include <chrono>

class TimeManager
{
    public:

        void Tick();

        double GetDeltaTime() const
        {
            if (m_DeltaTime > m_threshold)
            {
                // If the delta time is too large, return a fixed delta time instead
                return m_FixedDeltaTime;
            }
            return m_DeltaTime;
        }

        double GetElapsedTime() const
        {
            return m_ElapsedTime;
        }

        uint64_t GetFrameCount() const
        {
            return m_FrameCount;
        }

        // For shader uTime
        float GetShaderTime() const
        {
            return static_cast<float>(m_ElapsedTime);
        }

    private:

        std::chrono::steady_clock::time_point m_LastFrameTime;
        std::chrono::steady_clock::time_point m_StartTime;
        double                                m_DeltaTime   = 0.0;
        double                                m_ElapsedTime = 0.0;
        uint64_t                              m_FrameCount  = 0;
        double                                m_FixedDeltaTime = 1.0 / 60.0; // Default fixed delta time (60 FPS)
        double                                m_threshold      = 0.1;        // Threshold for detecting large jumps in time
};
