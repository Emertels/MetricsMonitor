#pragma once
#include <memory>
#include "OpenHardwareMonitorGlobal.h"
#include <map>
#include <string>

namespace OpenHardwareMonitorApi
{
    class IOpenHardwareMonitor
    {
    public:
        virtual void GetHardwareInfo() = 0;     //Fetch hardware info once
        virtual float CpuTemperature() = 0;     //Return retrieved CPU temperature
        virtual float GpuTemperature() = 0;     //Return retrieved GPU temperature
        virtual float HDDTemperature() = 0;     //Return retrieved hard disk temperature
        virtual float MainboardTemperature() = 0;   //Return retrieved motherboard temperature
        virtual float GpuUsage() = 0;           //Return retrieved GPU utilization
        virtual float CpuFreq() = 0;            //Return retrieved CPU frequency
        virtual float CpuUsage() = 0;           //Return retrieved CPU utilization
        virtual const std::map<std::wstring, float>& AllHDDTemperature() = 0;   //Return temperatures of all hard disks. Map key is hard disk name, value is hard disk temperature
        virtual const std::map<std::wstring, float>& AllCpuTemperature() = 0;   //Return temperatures of all CPUs (cores). Map key is CPU name, value is hard disk temperature
        virtual const std::map<std::wstring, float>& AllHDDUsage() = 0;         //Return usage of all hard disks

        virtual void SetCpuEnable(bool enable) = 0;
        virtual void SetGpuEnable(bool enable) = 0;
        virtual void SetHddEnable(bool enable) = 0;
        virtual void SetMainboardEnable(bool enable) = 0;
    };

    OPENHARDWAREMONITOR_API std::shared_ptr<IOpenHardwareMonitor> CreateInstance();
    OPENHARDWAREMONITOR_API std::wstring GetErrorMessage();
}
