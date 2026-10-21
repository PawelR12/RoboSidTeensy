/**
/   _           __
/  |_) _ |_  _ (_  o  _|
/  | \(_)|_)(_)__) | (_|
/
/   @date: 21.10.2026
/   @author: pawrap
/   @brief: Debug service that enables dev shell
*/
#pragma once

#include <ServiceTemplate/Service.hpp>
#include <Arduino.h>

using namespace types;

namespace services
{
    class DevShell : public ServiceTemplate
    {
      private:
        HardwareSerial& m_Serial;

      public:
        DevShell(const char *serviceName, configSTACK_DEPTH_TYPE stackDepth,
                  const UBaseType_t servicePriority, StackType_t *stackBuffer,
                  StaticTask_t *taskBuffer, HardwareSerial& hwSerial);

        [[noreturn]] void task() override;
    };

} // namespace services