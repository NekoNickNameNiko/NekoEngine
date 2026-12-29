#include <Managers/time_manager.h>

void TimeManager::Tick()
{
    std::chrono::high_resolution_clock::time_point currentTime = std::chrono::high_resolution_clock::now();
    m_DeltaTime                                                = std::chrono::duration<double>(currentTime - m_LastFrameTime).count();
    m_ElapsedTime += m_DeltaTime;
    m_LastFrameTime = currentTime;
}
