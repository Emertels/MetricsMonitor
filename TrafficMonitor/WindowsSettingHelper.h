#pragma once
class CWindowsSettingHelper
{
public:
    static bool IsWindows10LightTheme();				//Check whether Windows is using the light theme
    static void CheckWindows10LightTheme();
    static bool IsDotNetFramework4Point5Installed();	//Check whether .NET Framework 4.5 is installed (https://docs.microsoft.com/zh-cn/dotnet/framework/migration-guide/how-to-determine-which-versions-are-installed)
    static bool IsTaskbarShowingInAllDisplays();        //Whether taskbars are shown on all monitors

    //Windows11 related settings
    static bool IsTaskbarWidgetsBtnShown();             //Whether the taskbar shows the "Widgets" button
    static bool IsTaskbarCenterAlign();                  //Whether the taskbar is centered

private:
    static LONG GetDWORDRegKeyData(HKEY hKey, const wstring& strValueName, DWORD& dwValueData);
    static bool GetDWORDRegKeyData(HKEY keyParent, const wstring& strKeyName, const wstring& strValueName, DWORD& dwValueData);

private:
    static 	bool m_light_theme;
};

