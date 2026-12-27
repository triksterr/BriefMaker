// @file ctor_initializers.cpp
// Реализация конструкторов со списками инициализации.

#include "ctor_initializers.h"

namespace app
{
Service::Service(int value, bool flag)
    : m_value(value)
    , m_flag(flag)
{
}

int Service::compute() const noexcept
{
    return m_value;
}

CallbackHolder::CallbackHolder(int seed) : m_seed(seed)
    , m_callback([this](int value)
      {
          (void)value;
          (void)m_seed;
      })
{
}
}
