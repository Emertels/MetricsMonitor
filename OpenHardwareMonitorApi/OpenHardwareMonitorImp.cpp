// DLL

#include "stdafx.h"

#include "OpenHardwareMonitorImp.h"
#include <vector>

namespace OpenHardwareMonitorApi
{
    static std::wstring error_message;

    // CRLStringC++std::wstring
    static std::wstring ClrStringToStdWstring(System::String^ str)
    {
        if (str == nullptr)
        {
            return std::wstring();
        }
        else
        {
            const wchar_t* chars = (const wchar_t*)(Runtime::InteropServices::Marshal::StringToHGlobalUni(str)).ToPointer();
            std::wstring os = chars;
            Runtime::InteropServices::Marshal::FreeHGlobal(IntPtr((void*)chars));
            return os;
        }
    }

    // Safely read a Nullable<float> sensor value without converting null to 0.0
    static bool TryReadSensorValue(ISensor^ sensor, float& value)
    {
        if (sensor == nullptr || !sensor->Value.HasValue)
            return false;
        float v = sensor->Value.Value;
        if (System::Single::IsNaN(v) || System::Single::IsInfinity(v))
            return false;
        value = v;
        return true;
    }


    std::shared_ptr<IOpenHardwareMonitor> CreateInstance()
    {
        std::shared_ptr<IOpenHardwareMonitor> pMonitor;
        try
        {
            MonitorGlobal::Instance()->Init();
            pMonitor = std::make_shared<COpenHardwareMonitor>();
        }
        catch (System::Exception^ e)
        {
            error_message = ClrStringToStdWstring(e->Message);
        }
        return pMonitor;
    }

    std::wstring GetErrorMessage()
    {
        return error_message;
    }

    float COpenHardwareMonitor::CpuTemperature()
    {
        return m_cpu_temperature;
    }

    float COpenHardwareMonitor::GpuTemperature()
    {
        if (m_gpu_nvidia_temperature >= 0)
            return m_gpu_nvidia_temperature;
        else if (m_gpu_ati_temperature >= 0)
            return m_gpu_ati_temperature;
        else
            return m_gpu_intel_temperature;
    }

    float COpenHardwareMonitor::HDDTemperature()
    {
        return m_hdd_temperature;
    }

    float COpenHardwareMonitor::MainboardTemperature()
    {
        return m_main_board_temperature;
    }

    float COpenHardwareMonitor::GpuUsage()
    {
        if (m_gpu_nvidia_usage >= 0)
            return m_gpu_nvidia_usage;
        else if (m_gpu_ati_usage >= 0)
            return m_gpu_ati_usage;
        else
            return m_gpu_intel_usage;
    }

    float COpenHardwareMonitor::CpuFreq()
    {
            return m_cpu_freq;
    }

    float COpenHardwareMonitor::CpuUsage()
    {
        return m_cpu_usage;
    }

    const std::map<std::wstring, float>& COpenHardwareMonitor::AllHDDTemperature()
    {
        return m_all_hdd_temperature;
    }

    const std::map<std::wstring, float>& COpenHardwareMonitor::AllCpuTemperature()
    {
        return m_all_cpu_temperature;
    }

    const std::map<std::wstring, float>& COpenHardwareMonitor::AllHDDUsage()
    {
        return m_all_hdd_usage;
    }

    void COpenHardwareMonitor::SetCpuEnable(bool enable)
    {
        MonitorGlobal::Instance()->computer->IsCpuEnabled = enable;
    }

    void COpenHardwareMonitor::SetGpuEnable(bool enable)
    {
        MonitorGlobal::Instance()->computer->IsGpuEnabled = enable;
    }

    void COpenHardwareMonitor::SetHddEnable(bool enable)
    {
        MonitorGlobal::Instance()->computer->IsStorageEnabled = enable;
    }

    void COpenHardwareMonitor::SetMainboardEnable(bool enable)
    {
        MonitorGlobal::Instance()->computer->IsMotherboardEnabled = enable;
    }

    bool COpenHardwareMonitor::GetCPUFreq(IHardware^ hardware, float& freq)
    {
        if (hardware == nullptr || hardware->Sensors == nullptr)
            return false;
        for (int i = 0; i < hardware->Sensors->Length; i++)
        {
            ISensor^ sensor = hardware->Sensors[i];
            if (sensor != nullptr && sensor->SensorType == SensorType::Clock)
            {
                String^ name = sensor->Name;
                float clock_val = 0;
                if (name != nullptr && name != L"Bus Speed" && TryReadSensorValue(sensor, clock_val))
                    m_all_cpu_clock[ClrStringToStdWstring(name)] = clock_val;
            }
        }
        if (m_all_cpu_clock.empty())
        {
            freq = -1;
            return false;
        }
        float sum{};
        for (const auto& item : m_all_cpu_clock)
            sum += item.second;
        freq = sum / m_all_cpu_clock.size() / 1000.0f;
        return true;
    }

    bool COpenHardwareMonitor::GetCpuUsage(IHardware^ hardware, float& cpu_usage)
    {
        if (hardware == nullptr || hardware->Sensors == nullptr)
            return false;
        float core_sum = 0;
        int core_count = 0;
        for (int i = 0; i < hardware->Sensors->Length; i++)
        {
            ISensor^ sensor = hardware->Sensors[i];
            if (sensor != nullptr && sensor->SensorType == SensorType::Load)
            {
                float load_val = 0;
                if (!TryReadSensorValue(sensor, load_val))
                    continue;
                if (sensor->Name == L"CPU Total")
                {
                    cpu_usage = load_val;
                    return true;
                }
                core_sum += load_val;
                core_count++;
            }
        }
        if (core_count > 0)
        {
            cpu_usage = core_sum / core_count;
            return true;
        }
        return false;
    }

    bool COpenHardwareMonitor::GetHardwareTemperature(IHardware^ hardware, float& temperature)
    {
        temperature = -1;
        if (hardware == nullptr)
            return false;
        std::vector<float> all_temperature;
        float core_temperature{ -1 };
        System::String^ temperature_name;
        switch (hardware->HardwareType)
        {
        case HardwareType::Cpu:
            temperature_name = L"Core Average";
            break;
        case HardwareType::GpuNvidia: case HardwareType::GpuAmd: case HardwareType::GpuIntel:
            temperature_name = L"GPU Core";
            break;
        default:
            break;
        }
        if (hardware->Sensors != nullptr)
        {
            for (int i = 0; i < hardware->Sensors->Length; i++)
            {
                ISensor^ sensor = hardware->Sensors[i];

                if (sensor != nullptr && sensor->SensorType == SensorType::Temperature)
                {
                    float cur_temperture = 0;
                    if (!TryReadSensorValue(sensor, cur_temperture))
                        continue;
                    all_temperature.push_back(cur_temperture);
                    if (sensor->Name == temperature_name) // temperature_namecore_temperature
                        core_temperature = cur_temperture;
                }
            }
        }
        if (core_temperature >= 0)
        {
            temperature = core_temperature;
            return true;
        }
        if (!all_temperature.empty())
        {

            float sum{};
            for (auto i : all_temperature)
                sum += i;
            temperature = sum / all_temperature.size();
            return true;
        }
        // SubHardware
        if (hardware->SubHardware != nullptr)
        {
            for (int i = 0; i < hardware->SubHardware->Length; i++)
            {
                if (GetHardwareTemperature(hardware->SubHardware[i], temperature))
                    return true;
            }
        }
        return false;
    }

    bool COpenHardwareMonitor::GetCpuTemperature(IHardware^ hardware, float& temperature)
    {
        temperature = -1;
        m_all_cpu_temperature.clear();
        if (hardware == nullptr || hardware->Sensors == nullptr)
            return false;
        for (int i = 0; i < hardware->Sensors->Length; i++)
        {
            ISensor^ sensor = hardware->Sensors[i];

            if (sensor != nullptr && sensor->SensorType == SensorType::Temperature)
            {
                float cur_temperture = 0;
                if (!TryReadSensorValue(sensor, cur_temperture))
                    continue;
                String^ name = sensor->Name != nullptr ? sensor->Name : L"CPU";
                // CPU
                m_all_cpu_temperature[ClrStringToStdWstring(name)] = cur_temperture;
            }
        }

        if (!m_all_cpu_temperature.empty())
        {
            float sum{};
            for (const auto& item : m_all_cpu_temperature)
                sum += item.second;
            temperature = sum / m_all_cpu_temperature.size();
        }
        return temperature > 0;
    }

    bool COpenHardwareMonitor::GetGpuUsage(IHardware^ hardware, float& gpu_usage)
    {
        if (hardware == nullptr || hardware->Sensors == nullptr)
            return false;
        float usage_max = 0;
        bool found = false;
        for (int i = 0; i < hardware->Sensors->Length; i++)
        {
            ISensor^ sensor = hardware->Sensors[i];

            if (sensor != nullptr && sensor->SensorType == SensorType::Load)
            {
                float cur_gpu_usage = 0;
                if (!TryReadSensorValue(sensor, cur_gpu_usage))
                    continue;
                if (sensor->Name == L"GPU Core")
                {
                    gpu_usage = cur_gpu_usage;
                    return true;
                }


                if (!found || cur_gpu_usage > usage_max)
                    usage_max = cur_gpu_usage;
                found = true;
            }
        }
        if (!found)
            return false;
        gpu_usage = usage_max;
        return true;
    }

    bool COpenHardwareMonitor::GetHddUsage(IHardware^ hardware, float& hdd_usage)
    {
        if (hardware == nullptr || hardware->Sensors == nullptr)
            return false;
        for (int i = 0; i < hardware->Sensors->Length; i++)
        {
            ISensor^ sensor = hardware->Sensors[i];

            if (sensor != nullptr && sensor->SensorType == SensorType::Load)
            {
                if (sensor->Name == L"Total Activity")
                {
                    return TryReadSensorValue(sensor, hdd_usage);
                }
            }
        }
        return false;
    }

    COpenHardwareMonitor::COpenHardwareMonitor()
    {
        ResetAllValues();
    }

    COpenHardwareMonitor::~COpenHardwareMonitor()
    {
        MonitorGlobal::Instance()->UnInit();
    }

    void COpenHardwareMonitor::ResetAllValues()
    {
        m_cpu_temperature = -1;
        m_gpu_nvidia_temperature = -1;
        m_gpu_ati_temperature = -1;
        m_gpu_intel_temperature = -1;
        m_hdd_temperature = -1;
        m_main_board_temperature = -1;
        m_gpu_nvidia_usage = -1;
        m_gpu_ati_usage = -1;
        m_gpu_intel_usage = -1;
        m_all_hdd_temperature.clear();
        m_all_cpu_temperature.clear();
        m_all_hdd_usage.clear();
        m_all_cpu_clock.clear();
        m_cpu_freq = -1;
        m_cpu_usage = -1;
    }

    void COpenHardwareMonitor::InsertValueToMap(std::map<std::wstring, float>& value_map, const std::wstring& key, float value)
    {
        auto iter = value_map.find(key);
        if (iter == value_map.end())
        {
            value_map[key] = value;
        }
        else
        {
            std::wstring key_exist = iter->first;
            size_t index = key_exist.rfind(L'#');   // #
            if (index != std::wstring::npos)
            {
                // #1
                int num = _wtoi(key_exist.substr(index + 1).c_str());
                num++;
                key_exist = key_exist.substr(0, index + 1);
                key_exist += std::to_wstring(num);
            }
            else // #" #1"
            {
                key_exist += L" #1";
            }
            value_map[key_exist] = value;
        }
    }

    void COpenHardwareMonitor::GetHardwareInfo()
    {
        ResetAllValues();
        error_message.clear();
        try
        {
            auto global = MonitorGlobal::Instance();
            if (global == nullptr || global->computer == nullptr)
                return;
            auto computer = global->computer;
            computer->Accept(global->updateVisitor);
            for (int i = 0; i < computer->Hardware->Count; i++)
            {

                switch (computer->Hardware[i]->HardwareType)
                {
                case HardwareType::Cpu:
                    if (m_cpu_temperature < 0)
                        GetCpuTemperature(computer->Hardware[i], m_cpu_temperature);
                    if (m_cpu_freq < 0)
                        GetCPUFreq(computer->Hardware[i], m_cpu_freq);
                    if (m_cpu_usage < 0)
                        GetCpuUsage(computer->Hardware[i], m_cpu_usage);
                    break;
                case HardwareType::GpuNvidia:
                    if (m_gpu_nvidia_temperature < 0)
                        GetHardwareTemperature(computer->Hardware[i], m_gpu_nvidia_temperature);
                    if (m_gpu_nvidia_usage < 0)
                        GetGpuUsage(computer->Hardware[i], m_gpu_nvidia_usage);
                    break;
                case HardwareType::GpuAmd:
                    if (m_gpu_ati_temperature < 0)
                        GetHardwareTemperature(computer->Hardware[i], m_gpu_ati_temperature);
                    if (m_gpu_ati_usage < 0)
                        GetGpuUsage(computer->Hardware[i], m_gpu_ati_usage);
                    break;
                case HardwareType::GpuIntel:
                    if (m_gpu_intel_temperature < 0)
                        GetHardwareTemperature(computer->Hardware[i], m_gpu_intel_temperature);
                    if (m_gpu_intel_usage < 0)
                        GetGpuUsage(computer->Hardware[i], m_gpu_intel_usage);
                    break;
                case HardwareType::Storage:
                {
                    float cur_hdd_temperature = -1;
                    GetHardwareTemperature(computer->Hardware[i], cur_hdd_temperature);
                    //m_all_hdd_temperature[ClrStringToStdWstring(computer->Hardware[i]->Name)] = cur_hdd_temperature;
                    InsertValueToMap(m_all_hdd_temperature, ClrStringToStdWstring(computer->Hardware[i]->Name), cur_hdd_temperature);
                    float cur_hdd_usage = -1;
                    GetHddUsage(computer->Hardware[i], cur_hdd_usage);
                    //m_all_hdd_usage[ClrStringToStdWstring(computer->Hardware[i]->Name)] = cur_hdd_usage;
                    InsertValueToMap(m_all_hdd_usage, ClrStringToStdWstring(computer->Hardware[i]->Name), cur_hdd_usage);
                    if (m_hdd_temperature < 0)
                        m_hdd_temperature = cur_hdd_temperature;
                }
                break;
                case HardwareType::Motherboard:
                    if (m_main_board_temperature < 0)
                        GetHardwareTemperature(computer->Hardware[i], m_main_board_temperature);
                    break;
                default:
                    break;
                }
            }
        }
        catch (System::Exception^ e)
        {
            error_message = ClrStringToStdWstring(e->Message);
        }
    }

    ////////////////////////////////////////////////////////////////////////////////////
    MonitorGlobal::MonitorGlobal()
    {

    }

    MonitorGlobal::~MonitorGlobal()
    {

    }

    void MonitorGlobal::Init()
    {
        updateVisitor = gcnew UpdateVisitor();
        computer = gcnew Computer();
        computer->Open();
    }

    void MonitorGlobal::UnInit()
    {
        if (computer != nullptr)
        {
            computer->Close();
            computer = nullptr;
        }
    }

}
