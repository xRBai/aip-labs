#include "Timer.h"

#include <iostream>

namespace NBenchmark
{
CTimer::CTimer(const std::string& label)
    : m_label(label), m_start(std::chrono::steady_clock::now())
{
}

CTimer::~CTimer()
{
    const auto elapsed = std::chrono::steady_clock::now() - m_start;
    const auto microseconds = std::chrono::duration<double, std::micro>(elapsed).count();
    std::cout << m_label << ": " << microseconds << " microseconds\n";
}
}
