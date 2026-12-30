#pragma once
class CFilePathHelper
{
public:
	CFilePathHelper(const wstring& file_path);
	CFilePathHelper(){}
	~CFilePathHelper();

	void SetFilePath(const wstring& file_path) { m_file_path = file_path; }

	wstring GetFileExtension(bool upper = false, bool width_dot = false) const;		//Get file extension (upper: uppercase; width_dot: include ".")
	wstring GetFileName() const;							//Get file name
	wstring GetFileNameWithoutExtension() const;			//Get file name (without extension)
	wstring GetFolderName() const;							//Get folder name
	wstring GetDir() const;									//Get directory
	wstring GetParentDir() const;							//Get parent directory
	wstring GetFilePath() const { return m_file_path; }		//Get full path
	const wstring& ReplaceFileExtension(const wchar_t* new_extension);		//Replace file extension and return the full file path
    wstring GetFilePathWithoutExtension() const;            //Get file path (without extension)
protected:
	wstring m_file_path;
};

