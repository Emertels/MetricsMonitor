#pragma once
class CUpdateHelper
{
public:
    CUpdateHelper();
    ~CUpdateHelper();

    enum class UpdateSource
    {
        GitHubSource,
        GiteeSource
    };

    void SetUpdateSource(UpdateSource update_source);

    bool CheckForUpdate();
    bool IsUpToDateNoReleases() const { return m_no_releases_yet; }

    // Numeric semantic version comparison:
    // returns > 0 if v1 > v2, 0 if equal, < 0 if v1 < v2
    static int CompareVersions(const std::wstring& v1, const std::wstring& v2);

    const std::wstring& GetVersion() const;
    const std::wstring& GetLink() const;
    const std::wstring& GetLink64() const;
    const std::wstring& GetLinkArm64ec() const;
    const std::wstring& GetReleasePageUrl() const { return m_release_page_url; }
    const std::wstring& GetAssetName() const { return m_asset_name; }
    unsigned long long GetAssetSize() const { return m_asset_size; }
    const std::wstring& GetAssetSha256() const { return m_asset_sha256; }
    const std::wstring& GetContentsEn() const;
    const std::wstring& GetContentsZhCn() const;
    const std::wstring& GetContentsZhTw() const;
    bool IsRowData();

private:
    bool CheckViaGitHubReleasesApi();
    void ParseUpdateInfo(wstring version_info);

private:
    std::wstring m_version;
    std::wstring m_link;
    std::wstring m_link64;
    std::wstring m_link_arm64ec;
    std::wstring m_release_page_url;
    std::wstring m_asset_name;
    unsigned long long m_asset_size{};
    std::wstring m_asset_sha256;
    std::wstring m_contents_en;
    std::wstring m_contents_zh_cn;
    std::wstring m_contents_zh_tw;
    bool m_row_data{ true };
    bool m_no_releases_yet{ false };
    UpdateSource m_update_source{ UpdateSource::GitHubSource };
};
