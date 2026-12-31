#include "stdafx.h"
#include "UpdateHelper.h"
#include "SimpleXML.h"
#include "Common.h"
#include <wininet.h>

#pragma comment(lib, "wininet.lib")

namespace
{
    bool IsTrustedForkUrl(const std::wstring& url)
    {
        if (url.empty())
            return false;
        if (url.compare(0, 8, L"https://") != 0)
            return false;
        const std::wstring rest = url.substr(8);
        return rest.compare(0, 35, L"github.com/Emertels/MetricsMonitor/") == 0;
    }

    bool IsValidVersionString(const std::wstring& ver)
    {
        if (ver.empty())
            return false;
        bool has_digit = false;
        for (wchar_t ch : ver)
        {
            if (iswdigit(ch))
                has_digit = true;
            else if (!iswalnum(ch) && ch != L'.' && ch != L'-')
                return false;
        }
        return has_digit;
    }

    std::wstring NormalizeVersionTag(std::wstring ver)
    {
        CCommon::StringNormalize(ver);
        if (!ver.empty() && (ver[0] == L'v' || ver[0] == L'V'))
            ver.erase(0, 1);
        return ver;
    }

    std::wstring Utf8ToWide(const std::string& utf8)
    {
        if (utf8.empty())
            return std::wstring();
        int len = ::MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), nullptr, 0);
        if (len <= 0)
            return std::wstring();
        std::wstring out(len, L'\0');
        ::MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), &out[0], len);
        return out;
    }

    bool HttpGetRawUtf8(const wchar_t* url, const wchar_t* accept, DWORD& status_code, std::string& out_body)
    {
        status_code = 0;
        out_body.clear();
        HINTERNET hInet = ::InternetOpenW(L"MetricsMonitor/" VERSION, INTERNET_OPEN_TYPE_PRECONFIG, nullptr, nullptr, 0);
        if (!hInet)
            return false;

        DWORD timeout_ms = 10000;
        ::InternetSetOptionW(hInet, INTERNET_OPTION_CONNECT_TIMEOUT, &timeout_ms, sizeof(timeout_ms));
        ::InternetSetOptionW(hInet, INTERNET_OPTION_RECEIVE_TIMEOUT, &timeout_ms, sizeof(timeout_ms));

        std::wstring headers = L"Accept: ";
        headers += (accept && accept[0]) ? accept : L"*/*";
        headers += L"\r\nCache-Control: no-cache\r\nPragma: no-cache\r\n";

        DWORD flags = INTERNET_FLAG_RELOAD | INTERNET_FLAG_NO_CACHE_WRITE | INTERNET_FLAG_SECURE | INTERNET_FLAG_PRAGMA_NOCACHE;
        HINTERNET hUrl = ::InternetOpenUrlW(hInet, url, headers.c_str(), static_cast<DWORD>(headers.size()), flags, 0);
        if (!hUrl)
        {
            ::InternetCloseHandle(hInet);
            return false;
        }

        DWORD status_size = sizeof(status_code);
        ::HttpQueryInfoW(hUrl, HTTP_QUERY_STATUS_CODE | HTTP_QUERY_FLAG_NUMBER, &status_code, &status_size, nullptr);

        char buf[4096];
        DWORD read_bytes = 0;
        while (::InternetReadFile(hUrl, buf, sizeof(buf), &read_bytes) && read_bytes > 0)
        {
            out_body.append(buf, read_bytes);
            if (out_body.size() > 2 * 1024 * 1024)
                break;
        }

        ::InternetCloseHandle(hUrl);
        ::InternetCloseHandle(hInet);
        return (status_code == 200);
    }

    std::wstring JsonUnescape(const std::wstring& s, size_t start, size_t& end_pos)
    {
        std::wstring out;
        size_t i = start;
        while (i < s.size())
        {
            wchar_t ch = s[i++];
            if (ch == L'"')
            {
                end_pos = i;
                return out;
            }
            if (ch == L'\\' && i < s.size())
            {
                wchar_t esc = s[i++];
                switch (esc)
                {
                case L'"': out.push_back(L'"'); break;
                case L'\\': out.push_back(L'\\'); break;
                case L'/': out.push_back(L'/'); break;
                case L'b': out.push_back(L'\b'); break;
                case L'f': out.push_back(L'\f'); break;
                case L'n': out.push_back(L'\n'); break;
                case L'r': out.push_back(L'\r'); break;
                case L't': out.push_back(L'\t'); break;
                case L'u':
                    if (i + 4 <= s.size())
                    {
                        wchar_t hex[5]{ s[i], s[i + 1], s[i + 2], s[i + 3], 0 };
                        wchar_t* stop = nullptr;
                        unsigned long cp = wcstoul(hex, &stop, 16);
                        if (stop == hex + 4)
                        {
                            out.push_back(static_cast<wchar_t>(cp));
                            i += 4;
                        }
                    }
                    break;
                default:
                    out.push_back(esc);
                    break;
                }
            }
            else
            {
                out.push_back(ch);
            }
        }
        end_pos = s.size();
        return out;
    }

    bool ExtractJsonTopString(const std::wstring& json, const wchar_t* key, std::wstring& out_val)
    {
        out_val.clear();
        std::wstring needle = std::wstring(L"\"") + key + L"\"";
        size_t pos = 0;
        int depth = 0;
        while (pos < json.size())
        {
            wchar_t ch = json[pos];
            if (ch == L'"')
            {
                size_t end_pos = pos + 1;
                std::wstring str = JsonUnescape(json, pos + 1, end_pos);
                if (depth == 1 && str == key)
                {
                    size_t p = end_pos;
                    while (p < json.size() && iswspace(json[p])) ++p;
                    if (p < json.size() && json[p] == L':')
                    {
                        ++p;
                        while (p < json.size() && iswspace(json[p])) ++p;
                        if (p < json.size() && json[p] == L'"')
                        {
                            size_t val_end = p + 1;
                            out_val = JsonUnescape(json, p + 1, val_end);
                            return true;
                        }
                    }
                }
                pos = end_pos;
                continue;
            }
            if (ch == L'{' || ch == L'[') ++depth;
            else if (ch == L'}' || ch == L']') --depth;
            ++pos;
        }
        return false;
    }

    struct GitHubAssetInfo
    {
        std::wstring name;
        std::wstring url;
        std::wstring sha256;
        unsigned long long size{};
    };

    bool ExtractJsonObjectString(const std::wstring& obj, const wchar_t* key, std::wstring& out_val)
    {
        return ExtractJsonTopString(obj, key, out_val);
    }

    bool ExtractJsonObjectUint64(const std::wstring& obj, const wchar_t* key, unsigned long long& out_val)
    {
        out_val = 0;
        size_t pos = 0;
        int depth = 0;
        while (pos < obj.size())
        {
            wchar_t ch = obj[pos];
            if (ch == L'"')
            {
                size_t end_pos = pos + 1;
                std::wstring str = JsonUnescape(obj, pos + 1, end_pos);
                if (depth == 1 && str == key)
                {
                    size_t p = end_pos;
                    while (p < obj.size() && iswspace(obj[p])) ++p;
                    if (p < obj.size() && obj[p] == L':')
                    {
                        ++p;
                        while (p < obj.size() && iswspace(obj[p])) ++p;
                        unsigned long long v = 0;
                        bool any = false;
                        while (p < obj.size() && iswdigit(obj[p]))
                        {
                            v = v * 10 + static_cast<unsigned long long>(obj[p] - L'0');
                            any = true;
                            ++p;
                        }
                        if (any)
                        {
                            out_val = v;
                            return true;
                        }
                    }
                }
                pos = end_pos;
                continue;
            }
            if (ch == L'{' || ch == L'[') ++depth;
            else if (ch == L'}' || ch == L']') --depth;
            ++pos;
        }
        return false;
    }

    void ExtractJsonAssets(const std::wstring& json, std::vector<GitHubAssetInfo>& assets)
    {
        assets.clear();
        size_t pos = json.find(L"\"assets\"");
        if (pos == std::wstring::npos)
            return;
        size_t arr_start = json.find(L'[', pos);
        if (arr_start == std::wstring::npos)
            return;
        int depth = 0;
        size_t arr_end = arr_start;
        for (size_t i = arr_start; i < json.size(); ++i)
        {
            if (json[i] == L'"')
            {
                size_t end_pos = i + 1;
                JsonUnescape(json, i + 1, end_pos);
                i = end_pos - 1;
                continue;
            }
            if (json[i] == L'[') ++depth;
            else if (json[i] == L']')
            {
                --depth;
                if (depth == 0)
                {
                    arr_end = i;
                    break;
                }
            }
        }
        if (arr_end <= arr_start)
            return;

        // Parse each top-level object {...} inside the assets array
        size_t i = arr_start + 1;
        while (i < arr_end)
        {
            if (json[i] == L'"')
            {
                size_t end_pos = i + 1;
                JsonUnescape(json, i + 1, end_pos);
                i = end_pos;
                continue;
            }
            if (json[i] == L'{')
            {
                int od = 0;
                size_t obj_start = i;
                size_t obj_end = i;
                for (size_t j = i; j < arr_end; ++j)
                {
                    if (json[j] == L'"')
                    {
                        size_t ep = j + 1;
                        JsonUnescape(json, j + 1, ep);
                        j = ep - 1;
                        continue;
                    }
                    if (json[j] == L'{') ++od;
                    else if (json[j] == L'}')
                    {
                        --od;
                        if (od == 0)
                        {
                            obj_end = j;
                            break;
                        }
                    }
                }
                if (obj_end > obj_start)
                {
                    std::wstring obj = json.substr(obj_start, obj_end - obj_start + 1);
                    GitHubAssetInfo a;
                    ExtractJsonObjectString(obj, L"name", a.name);
                    ExtractJsonObjectString(obj, L"browser_download_url", a.url);
                    ExtractJsonObjectUint64(obj, L"size", a.size);
                    std::wstring digest;
                    if (ExtractJsonObjectString(obj, L"digest", digest))
                    {
                        std::wstring low_d = digest;
                        std::transform(low_d.begin(), low_d.end(), low_d.begin(), ::towlower);
                        if (low_d.compare(0, 7, L"sha256:") == 0)
                            a.sha256 = low_d.substr(7);
                        else if (low_d.size() == 64)
                            a.sha256 = low_d;
                    }
                    if (!a.url.empty())
                        assets.push_back(std::move(a));
                    i = obj_end + 1;
                    continue;
                }
            }
            ++i;
        }
    }

    std::wstring ToLower(std::wstring s)
    {
        std::transform(s.begin(), s.end(), s.begin(), ::towlower);
        return s;
    }

    std::vector<int> ParseVersionParts(const std::wstring& raw)
    {
        std::wstring v = NormalizeVersionTag(raw);
        std::vector<int> parts;
        int current = 0;
        bool in_num = false;
        for (wchar_t ch : v)
        {
            if (iswdigit(ch))
            {
                current = current * 10 + (ch - L'0');
                in_num = true;
            }
            else if (ch == L'.')
            {
                parts.push_back(in_num ? current : 0);
                current = 0;
                in_num = false;
            }
            else
            {
                break;
            }
        }
        if (in_num || !parts.empty())
            parts.push_back(in_num ? current : 0);
        return parts;
    }
}

CUpdateHelper::CUpdateHelper()
{
}

CUpdateHelper::~CUpdateHelper()
{
}

void CUpdateHelper::SetUpdateSource(UpdateSource update_source)
{
    m_update_source = update_source;
}

int CUpdateHelper::CompareVersions(const std::wstring& v1, const std::wstring& v2)
{
    auto p1 = ParseVersionParts(v1);
    auto p2 = ParseVersionParts(v2);
    size_t max_len = (std::max)(p1.size(), p2.size());
    for (size_t i = 0; i < max_len; ++i)
    {
        int a = (i < p1.size()) ? p1[i] : 0;
        int b = (i < p2.size()) ? p2[i] : 0;
        if (a != b)
            return (a > b) ? 1 : -1;
    }
    return 0;
}

bool CUpdateHelper::CheckViaGitHubReleasesApi()
{
    DWORD status_code = 0;
    std::string body_utf8;
    // Append timestamp cache-buster so GitHub Fastly CDN (max-age=60) and proxies never serve a stale release
    wchar_t api_url[160]{};
    swprintf_s(api_url, L"https://api.github.com/repos/Emertels/MetricsMonitor/releases/latest?_=%llu",
        static_cast<unsigned long long>(::GetTickCount64()));
    bool ok = HttpGetRawUtf8(
        api_url,
        L"application/vnd.github+json",
        status_code,
        body_utf8);

    if (status_code == 404)
    {
        // Repository exists but has no published releases yet
        m_no_releases_yet = true;
        return true;
    }
    if (!ok || body_utf8.empty())
        return false;

    std::wstring json = Utf8ToWide(body_utf8);
    std::wstring tag, html_url, body;
    if (!ExtractJsonTopString(json, L"tag_name", tag))
        return false;

    tag = NormalizeVersionTag(tag);
    if (!IsValidVersionString(tag))
        return false;

    ExtractJsonTopString(json, L"html_url", html_url);
    ExtractJsonTopString(json, L"body", body);

    std::vector<GitHubAssetInfo> assets;
    ExtractJsonAssets(json, assets);

    GitHubAssetInfo picked_x64, picked_x86, picked_arm64;
    for (const auto& asset : assets)
    {
        if (!IsTrustedForkUrl(asset.url))
            continue;
        std::wstring low = ToLower(asset.url);
        bool is_lite = (low.find(L"lite") != std::wstring::npos);
        bool is_zip = (low.find(L".zip") != std::wstring::npos);
        if (!is_zip || is_lite)
            continue;
        if (low.find(L"arm64") != std::wstring::npos)
            picked_arm64 = asset;
        else if (low.find(L"x64") != std::wstring::npos)
            picked_x64 = asset;
        else if (low.find(L"x86") != std::wstring::npos)
            picked_x86 = asset;
    }

    std::wstring fallback_url = IsTrustedForkUrl(html_url)
        ? html_url
        : L"https://github.com/Emertels/MetricsMonitor/releases";

    m_version = tag;
    m_release_page_url = fallback_url;
    m_link64 = !picked_x64.url.empty() ? picked_x64.url : fallback_url;
    m_link = !picked_x86.url.empty() ? picked_x86.url : fallback_url;
    m_link_arm64ec = !picked_arm64.url.empty() ? picked_arm64.url : fallback_url;

#ifdef _M_X64
    const GitHubAssetInfo& active_asset = picked_x64;
#elif defined _M_ARM64EC
    const GitHubAssetInfo& active_asset = picked_arm64;
#else
    const GitHubAssetInfo& active_asset = picked_x86;
#endif
    m_asset_name = active_asset.name;
    m_asset_size = active_asset.size;
    m_asset_sha256 = active_asset.sha256;

    // Normalize line breaks for dark message box
    CString notes = body.c_str();
    notes.Replace(L"\r\n", L"\n");
    notes.Replace(L"\n", L"\r\n");
    m_contents_en = notes.GetString();
    m_contents_zh_cn = m_contents_en;
    m_contents_zh_tw = m_contents_en;
    m_row_data = true;
    return true;
}

bool CUpdateHelper::CheckForUpdate()
{
    m_version.clear();
    m_link.clear();
    m_link64.clear();
    m_link_arm64ec.clear();
    m_release_page_url.clear();
    m_asset_name.clear();
    m_asset_size = 0;
    m_asset_sha256.clear();
    m_contents_en.clear();
    m_contents_zh_cn.clear();
    m_contents_zh_tw.clear();
    m_no_releases_yet = false;
    m_update_source = UpdateSource::GitHubSource;

    // GitHub Releases API only (exact latest published release tag, assets, and notes)
    return CheckViaGitHubReleasesApi();
}

void CUpdateHelper::ParseUpdateInfo(wstring version_info)
{
    CSimpleXML version_xml;
    version_xml.LoadXMLContentDirect(version_info);

    std::wstring ver = NormalizeVersionTag(version_xml.GetNode(L"version"));
    if (!IsValidVersionString(ver))
        return;

    wstring str_source_tag = L"GitHub";
    wstring str_link_tag, str_link_tag_x64, str_link_tag_arm64ec;
#ifdef WITHOUT_TEMPERATURE
    str_link_tag = L"link_without_temperature";
    str_link_tag_x64 = L"link_without_temperature_x64";
    str_link_tag_arm64ec = L"link_without_temperature_arm64ec";
#else
    str_link_tag = L"link";
    str_link_tag_x64 = L"link_x64";
    str_link_tag_arm64ec = L"link_arm64ec";
#endif
    wstring link64 = version_xml.GetNode(str_link_tag_x64.c_str(), str_source_tag.c_str());
    wstring link = version_xml.GetNode(str_link_tag.c_str(), str_source_tag.c_str());
    wstring link_arm64ec = version_xml.GetNode(str_link_tag_arm64ec.c_str(), str_source_tag.c_str());

    // Enforce HTTPS + trusted Emertels/MetricsMonitor GitHub URLs only
    if ((!link.empty() && !IsTrustedForkUrl(link))
        || (!link64.empty() && !IsTrustedForkUrl(link64))
        || (!link_arm64ec.empty() && !IsTrustedForkUrl(link_arm64ec)))
    {
        return;
    }

    m_version = ver;
    m_link = link;
    m_link64 = link64;
    m_link_arm64ec = link_arm64ec;

    CString contents_zh_cn = version_xml.GetNode(L"contents_zh_cn", L"update_contents").c_str();
    CString contents_en = version_xml.GetNode(L"contents_en", L"update_contents").c_str();
    CString contents_zh_tw = version_xml.GetNode(L"contents_zh_tw", L"update_contents").c_str();
    contents_zh_cn.Replace(L"\\n", L"\r\n");
    contents_en.Replace(L"\\n", L"\r\n");
    contents_zh_tw.Replace(L"\\n", L"\r\n");
    m_contents_zh_cn = contents_zh_cn;
    m_contents_en = contents_en;
    m_contents_zh_tw = contents_zh_tw;
}

const std::wstring& CUpdateHelper::GetVersion() const
{
    return m_version;
}

const std::wstring& CUpdateHelper::GetLink() const
{
    return m_link;
}

const std::wstring& CUpdateHelper::GetLink64() const
{
    return m_link64;
}

const std::wstring& CUpdateHelper::GetLinkArm64ec() const
{
    return m_link_arm64ec;
}

const std::wstring& CUpdateHelper::GetContentsEn() const
{
    return m_contents_en;
}

const std::wstring& CUpdateHelper::GetContentsZhCn() const
{
    return m_contents_zh_cn;
}

const std::wstring& CUpdateHelper::GetContentsZhTw() const
{
    return m_contents_zh_tw;
}

bool CUpdateHelper::IsRowData()
{
    return m_row_data;
}
