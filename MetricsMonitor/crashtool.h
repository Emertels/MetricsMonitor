#pragma once

namespace CRASHREPORT
{
    /**@brief
        Enable dump mode
        When enabled, generates a dump file on crash in C:\Users\<username>\AppData\Local\Temp
        File name format: crash_time_app_name.exe.dmp
        As follows
        20150116174802_CrashShare.exe.dmp
    */
    void StartCrashReport();
}