#pragma once
#include "PluginInterface.h"
#include <map>
#include "TaskbarItemOrderHelper.h"
#include <functional>

typedef ITMPlugin* (*pfTMPluginGetInstance)();

//Used to load and manage plugins
class CPluginManager
{
public:
    //Plugin status
    enum class PluginState
    {
        PS_SUCCEED,             //Loaded successfully
        PS_MUDULE_LOAD_FAILED,  //Failed to load DLL
        PS_FUNCTION_GET_FAILED, //Failed to get plugin function
        PS_VERSION_NOT_SUPPORT, //Plugin version is not supported
        PS_DISABLE              //Disabled
    };

    //Plugin info
    struct PluginInfo
    {
        wstring file_path;      //File path
        HMODULE plugin_module{};  //dll module
        ITMPlugin* plugin{};      //Plugin object
        std::vector<IPluginItem*> plugin_items; //All display items provided by the plugin
        PluginState state{};    //Plugin status
        DWORD error_code{};     //Error code (return value of GetLastError)
        std::map<ITMPlugin::PluginInfoIndex, std::wstring> properties;    //Plugin properties
        std::wstring Property(ITMPlugin::PluginInfoIndex) const;
    };

    CPluginManager();
    ~CPluginManager();
    void LoadPlugins();

    const std::vector<IPluginItem*>& GetPluginItems() const;
    const std::vector<PluginInfo>& GetPlugins() const;
    IPluginItem* GetItemById(const std::wstring& item_id);
    IPluginItem* GetItemByIndex(int index);
    int GetItemIndex(IPluginItem* item) const;
    ITMPlugin* GetPluginByItem(IPluginItem* pItem);
    int GetPluginIndex(ITMPlugin* plugin) const;

    //Iterate over all plugins
    //func: parameter is the visited ITMPlugin object
    void EnumPlugin(std::function<void(ITMPlugin*)> func) const;

    //Iterate over all plugin items
    //func: parameter is the visited IPluginItem object
    void EnumPluginItem(std::function<void(IPluginItem*)> func) const;

    const std::set<CommonDisplayItem>& AllDisplayItemsWithPlugins();

    int GetItemWidth(IPluginItem* pItem, CDC* pDC);

private:
    static void ReplacePluginDrawTextFunction(HMODULE plgin_dll_module) noexcept;
    static void ReplaceMfcDrawTextFunction() noexcept;

private:
    std::vector<IPluginItem*> m_plugins;
    std::vector<PluginInfo> m_modules;
    std::set<CommonDisplayItem> m_all_display_items_with_plugins;   //All taskbar display items including plugins
    std::map<IPluginItem*, ITMPlugin*> m_plguin_item_map;          //Map for looking up the plugin corresponding to a plugin item
};
