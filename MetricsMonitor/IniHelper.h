//INI read/write helper class
//When using, pass the ini file path through the constructor parameter
//When writing to an ini file, call Save() at the end to persist changes to disk
//Save as UTF8_BOM by default; to save as ANSI, call SetSaveAsUTF8(false);
#pragma once

class CIniHelper
{
public:
	// Load ini file from disk
	// file_path: file path
	// force_utf8: if true, force UTF-8 decoding; otherwise decode as UTF-8 only if a UTF-8 BOM is present
	CIniHelper(const wstring& file_path, bool force_utf8 = false);
    // Load ini from resource file (read-only)
    CIniHelper(UINT id, bool is_utf8 = true);
    CIniHelper();
	~CIniHelper();

    void FromDirectString(const wstring& str_content);

	void SetSaveAsUTF8(bool utf8);

	void WriteString(const wchar_t* AppName, const wchar_t* KeyName, const wstring& str);
	wstring GetString(const wchar_t* AppName, const wchar_t* KeyName, const wchar_t* default_str) const;
	bool GetString(const wchar_t* AppName, const wchar_t* KeyName, wstring& str) const;
	void WriteInt(const wchar_t * AppName, const wchar_t * KeyName, int value);
	int GetInt(const wchar_t * AppName, const wchar_t * KeyName, int default_value) const;
	void WriteBool(const wchar_t * AppName, const wchar_t * KeyName, bool value);
	bool GetBool(const wchar_t * AppName, const wchar_t * KeyName, bool default_value) const;
	void WriteIntArray(const wchar_t * AppName, const wchar_t * KeyName, const int* values, int size);		//Write an int array with size elements
	void GetIntArray(const wchar_t * AppName, const wchar_t * KeyName, int* values, int size, int default_value = 0) const;		//Read an int array into values with element count size
	void WriteBoolArray(const wchar_t * AppName, const wchar_t * KeyName, const bool* values, int size);
	void GetBoolArray(const wchar_t * AppName, const wchar_t * KeyName, bool* values, int size, bool default_value = false) const;
    void WriteStringList(const wchar_t* AppName, const wchar_t* KeyName, const vector<wstring>& values);      //Write a list of strings; since strings are wrapped in quotes when saved to the ini file, they must not contain quotes
    void GetStringList(const wchar_t* AppName, const wchar_t* KeyName, vector<wstring>& values, const vector<wstring>& default_value) const;

    // Get all AppName entries with the specified prefix (excluding the prefix)
    vector<wstring> GetAllAppName(const wstring& prefix) const;
    // Get all key-value pairs under an AppName
    void GetAllKeyValues(const wstring& AppName, std::map<wstring, wstring>& map) const;

	//Remove a section
	bool RemoveSection(const wstring& AppName);

	bool Save();		//Save the ini file to disk; return true on success

protected:
	wstring m_file_path;
	wstring m_ini_str;
	bool m_save_as_utf8{ true };		//Whether to save with UTF8 encoding

    static void UnEscapeString(wstring& str);
    void _WriteString(const wchar_t* AppName, const wchar_t* KeyName, const wstring& str);
	bool _GetString(const wchar_t* AppName, const wchar_t* KeyName, wstring& str) const;

    static wstring MergeStringList(const vector<wstring>& values);
    static void SplitStringList(vector<wstring>& values, const wstring& str_value);
};
