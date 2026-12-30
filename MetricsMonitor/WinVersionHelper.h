#pragma once
class CWinVersionHelper
{
public:
	CWinVersionHelper();
	~CWinVersionHelper();

	bool IsWindows11OrLater() const;			//Check whether the current Windows version is Windows 11 or later
	bool IsWindows10FallCreatorOrLater() const;		//Check whether the current Windows version is Windows 10 Fall Creators Update or later
	bool IsWindows7() const;					//Check whether the Windows version is Windows 7
	bool IsWindows8Or8point1() const;			//Check whether the Windows version is Windows 8 or Windows 8.1
    bool IsWindows8Point1OrLater() const;       //Check whether the Windows version is greater than or equal to Windows 8.1
    bool IsWindows8OrLater() const;
    bool IsWindows10OrLater() const;
	bool IsWine() const;						//Check whether running under Wine

	int GetMajorVersion() const { return m_major_version; }
	int GetMinorVersion() const { return m_minor_version; }
	int GetBuildNumber() const { return m_build_number; }
protected:
	int m_major_version{};
	int m_minor_version{};
	int m_build_number{};
	bool m_is_wine{};
};
