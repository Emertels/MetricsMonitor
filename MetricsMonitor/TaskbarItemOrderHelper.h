#pragma once
#include "DisplayItem.h"

class CTaskbarItemOrderHelper
{
public:
    CTaskbarItemOrderHelper(bool displayed_only = false);

    void Init();

    //Get each display item for the taskbar window in the configured order
    std::vector<CommonDisplayItem> GetAllDisplayItemsWithOrder() const;

    void FromString(const std::wstring& str);
    std::wstring ToString() const;
    void SetOrder(const vector<int>& item_order);
    const vector<int>& GetItemOrderConst() const;
    vector<int>& GetItemOrder();

    static CString GetItemDisplayName(CommonDisplayItem item);
    static bool IsItemDisplayed(CommonDisplayItem item);
    static std::vector<int> GetDefaultItemOrder();
    static DisplayItemSet GetDefaultDisplayItems();

private:
    //Normalize items in m_item_order: remove indices exceeding the display item count and append any missing indices
    void NormalizeItemOrder();

private:
    vector<int> m_item_order;   //Store order of each item
    vector<CommonDisplayItem> m_all_item_in_default_order;    //All display items saved in default order
    bool m_displayed_only;
};
