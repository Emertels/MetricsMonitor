/*********************************************************
* MetricsMonitor Plugin Interface
**********************************************************/
#pragma once

class IPluginDrawer;

//Interface for plugin display items
class IPluginItem
{
public:
    /**
     * @brief   Gets the display item name.
     * @return  const wchar_t*
     */
    virtual const wchar_t* GetItemName() const = 0;

    /**
     * @brief   Gets the unique ID of the display item.
     * @return  const wchar_t*
     */
    virtual const wchar_t* GetItemId() const = 0;

    /**
     * @brief   Gets the item label text.
     * @return  const wchar_t*
     */
    virtual const wchar_t* GetItemLableText() const = 0;

    /**
     * @brief   Gets the item value text.
     * @detail  Because this function may be called frequently, do not fetch monitoring data here;
     *  Instead, fetch and cache the data in ITMPlugin::DataRequired, then return the cached value here.
     * @return  const wchar_t*
     */
    virtual const wchar_t* GetItemValueText() const = 0;

    /**
     * @brief   Gets the sample item value text.
     * @detail  The length of the string returned here is used to calculate the width of the display area.
     * @return  const wchar_t*
     */
    virtual const wchar_t* GetItemValueSampleText() const = 0;

    /**
     * @brief   Whether the display area is custom-drawn by the plugin.
     * @detail
     *  If it returns false, the host app draws the display area from GetItemLableText and GetItemValueText, and overriding DrawItem has no effect.
     *  If you override this function to return true, you must also override DrawItem to draw the display area,
     *  in that case, the return values of GetItemLableText, GetItemValueText, and GetItemValueSampleText are ignored by the host app.
     * @return  bool
     */
    virtual bool IsCustomDraw() const { return false; }

    /**
     * @brief   Gets the width of the display area.
     * @detail
     *  Overriding this function only takes effect when CustomDraw() returns true.
     *  The returned value is the width at 96 DPI (100%); the host app automatically scales it proportionally to the current system DPI,
     *  Therefore, you do not need to return different values for different DPI settings.
     *  Note that this return value represents the minimum width required for custom drawing; parameter w in DrawItem may be larger.
     * @return  int
     */
    virtual int GetItemWidth() const { return 0; }

    /**
     * @brief   Custom draw function for the display area; overriding only takes effect when CustomDraw() returns true.
     * @param   void * hDC Drawing device context handle
     * @param   int x Drawing rectangle
     * @param   int y
     * @param   int w
     * @param   int h
     * @param   bool dark_mode true for dark mode, false for light mode
     * @return  void
     */
    virtual void DrawItem(void* hDC, int x, int y, int w, int h, bool dark_mode) {}

    /**
     * @brief   Gets the width of the display area.
     * @detail
     *  Overriding this function only takes effect when CustomDraw() returns true.
     *  Unlike GetItemWidth, this function lets the plugin compute the required width using hDC;
     *  It returns the actual width; the host app does not scale the return value by the current system DPI.
     *  Note that this return value represents the minimum width required for custom drawing; parameter w in DrawItem may be larger.
     * @param   void * hDC Drawing device context handle
     * @return  int
     */
    virtual int GetItemWidthEx(void* hDC) const { return 0; }

    /** Mouse event type */
    enum MouseEventType
    {
        MT_LCLICKED,    /**< Left mouse button clicked */
        MT_RCLICKED,    /**< Right mouse button clicked */
        MT_DBCLICKED,   /**< Left mouse button double-clicked */
        MT_WHEEL_UP,    /**< Mouse wheel scrolled up */
        MT_WHEEL_DOWN,  /**< Mouse wheel scrolled down */
    };

    enum MouseEventFlag
    {
        MF_TASKBAR_WND = 1 << 0,        /**< Whether this is a taskbar window mouse event */
    };

    /**
     * @brief   Called by the host app when a mouse event occurs on the plugin display area.
     * @param   MouseEventType type Mouse event type
     * @param   int x Mouse cursor x-coordinate
     * @param   int y Mouse cursor y-coordinate
     * @param   void* hWnd Handle to the window that generated this mouse event (main or taskbar window)
     * @param   int flag Combination of MouseEventFlag enum constants
     * @return  int Returning non-zero tells the host app the plugin fully handled this mouse event, so the host performs no further handling.
     *   For example, when type is MT_RCLICKED, returning 0 opens the host app's context menu; returning non-zero suppresses further host handling.
     */
    virtual int OnMouseEvent(MouseEventType type, int x, int y, void* hWnd, int flag) { return 0; }

    enum KeyboardEventFlag
    {
        KF_TASKBAR_WND = 1 << 0,        /**< Whether this is a taskbar window keyboard event */
    };

    /**
     * @brief   Called by the host app when a keyboard event occurs on the plugin display area.
     * @param   int key Pressed key
     * @param   bool ctrl Whether Ctrl is pressed
     * @param   bool shift Whether Shift is pressed
     * @param   bool alt Whether Alt is pressed
     * @param   void* hWnd Handle to the window that generated this keyboard event (main or taskbar window)
     * @param   int flag Combination of KeyboardEventFlag enum constants
     * @return  int Returning non-zero tells the host app the plugin fully handled this keyboard event, so the host performs no further handling.
     */
    virtual int OnKeboardEvent(int key, bool ctrl, bool shift, bool alt, void* hWnd, int flag) { return 0; }

    enum ItemInfoType
    {

    };
    //Reserved interface
    virtual void* OnItemInfo(ItemInfoType, void* para1, void* para2) { return 0; }

    /**
     * @brief   Whether to display this item's resource usage graph in the taskbar.
     * @return  1: show, 0: hide
     */
    virtual int IsDrawResourceUsageGraph() const { return 0; }

    /**
     * @brief   Gets the resource usage graph value. Valid when IsDrawResourceUsageGraphType returns non-zero.
     * @return  float Resource usage graph value in range 0.0~1.0.
     */
    virtual float GetResourceUsageGraphValue() const { return 0.0; }

    /**
     * @brief   Custom draw function for the display area; overriding only takes effect when CustomDraw() returns true.
     * @param   IPluginDrawer* pDrawer Pointer to the plugin drawing interface
     * @param   int x Drawing rectangle
     * @param   int y
     * @param   int w
     * @param   int h
     * @param   bool dark_mode true for dark mode, false for light mode
     * @return  bool
     */
    virtual bool DrawItemEx(IPluginDrawer* pDrawer, int x, int y, int w, int h, bool dark_mode) { return false; }

    /**
     * @brief   Whether to occupy two lines exclusively in the taskbar.
     * @return  1: yes, 0: no
     */
    virtual int IsDoubleLineExclusive() const { return 0; }
};

class IMetricsMonitor;

///////////////////////////////////////////////////////////////////////////////////////////////////////
//Plugin interface
class ITMPlugin
{
public:
    /**
     * @brief   Plugin interface version; only changed when the plugin interface is modified.
     * @attention Plugin developers must not modify this return value or override this virtual function.
     * @return  int
     */
    virtual int GetAPIVersion() const { return 8; }

    /**
     * @brief   Gets a plugin display item object.
     * @detail  A plugin DLL can provide multiple objects implementing IPluginItem, corresponding to multiple display items.
     *  When index is >= 0 and < the number of IPluginItem objects, return a pointer to that object's IPluginItem interface; otherwise return nullptr.
     *  For example, if the plugin provides two display items, return the corresponding IPluginItem object when index is 0 or 1, and nullptr for all other values.
     * @param   int index Object index
     * @return  IPluginItem* Plugin display item object
     */
    virtual IPluginItem* GetItem(int index) = 0;

    /**
     * @brief   Called periodically by the host app; the plugin should fetch monitoring data once inside this function.
     */
    virtual void DataRequired() = 0;

    /** Return value of the options dialog */
    enum OptionReturn
    {
        OR_OPTION_CHANGED,          /**< Options were changed in the options dialog */
        OR_OPTION_UNCHANGED,        /**< Options were not changed in the options dialog */
        OR_OPTION_NOT_PROVIDED      /**< Options dialog not provided */
    };

    /**
     * @brief   Called by the host app to open the plugin options dialog.
     * @detail  Overriding this function is optional. If the plugin provides an options UI, override it and return OR_OPTION_CHANGED or OR_OPTION_UNCHANGED.
     * @param   void * hParent Parent window handle
     *  Returning OR_OPTION_NOT_PRVIDED indicates the plugin does not provide an options dialog.
     * @return  ITMPlugin::OptionReturn
     */
    virtual OptionReturn ShowOptionsDialog(void* hParent) { return OR_OPTION_NOT_PROVIDED; }

    /** Plugin info index */
    enum PluginInfoIndex
    {
        TMI_NAME,           /**< Name */
        TMI_DESCRIPTION,    /**< Description */
        TMI_AUTHOR,         /**< Author */
        TMI_COPYRIGHT,      /**< Copyright */
        TMI_VERSION,        /**< Version */
        TMI_URL,            /**< Homepage */
        TMI_MAX             /**< Maximum plugin info index */
    };

    /**
     * @brief   Gets plugin info corresponding to the given index.
     */
    virtual const wchar_t* GetInfo(PluginInfoIndex index) = 0;

    /** Host app monitoring info */
    struct MonitorInfo
    {
        unsigned long long up_speed{};
        unsigned long long down_speed{};
        int cpu_usage{};
        int memory_usage{};
        int gpu_usage{};
        int hdd_usage{};
        int cpu_temperature{};
        int gpu_temperature{};
        int hdd_temperature{};
        int main_board_temperature{};
        int cpu_freq{};
    };

    /**
     * @brief   Called by the host app to pass all collected monitoring info to the plugin.
     */
    virtual void OnMonitorInfo(const MonitorInfo& monitor_info) {}

    /**
     * @brief   Gets the tooltip text to display for the plugin.
     */
    virtual const wchar_t* GetTooltipInfo() { return L""; }

    enum ExtendedInfoIndex
    {
        EI_LABEL_TEXT_COLOR,    //Label text color for drawing
        EI_VALUE_TEXT_COLOR,    //Value text color for drawing
        EI_DRAW_TASKBAR_WND,    //Whether to draw the taskbar window

        //Main window option settings
        EI_NAIN_WND_NET_SPEED_SHORT_MODE,   //Compact network speed display mode
        EI_MAIN_WND_SPERATE_WITH_SPACE,     //Separate value and unit with a space
        EI_MAIN_WND_UNIT_BYTE,              //Whether the network speed unit uses B (bytes)
        EI_MAIN_WND_UNIT_SELECT,            //Network speed unit selection (0: auto, 1: fixed KB/s, 2: fixed MB/s)
        EI_MAIN_WND_NOT_SHOW_UNIT,          //Do not display network speed unit
        EI_MAIN_WND_NOT_SHOW_PERCENT,       //Do not display percent sign

        //Taskbar window settings
        EI_TASKBAR_WND_NET_SPEED_SHORT_MODE,    //Compact network speed display mode
        EI_TASKBAR_WND_SPERATE_WITH_SPACE,      //Separate value and unit with a space
        EI_TASKBAR_WND_VALUE_RIGHT_ALIGN,       //Right-align values
        EI_TASKBAR_WND_NET_SPEED_WIDTH,         //Network speed data width
        EI_TASKBAR_WND_UNIT_BYTE,               //Whether the network speed unit uses B (bytes)
        EI_TASKBAR_WND_UNIT_SELECT,             //Network speed unit selection (0: auto, 1: fixed KB/s, 2: fixed MB/s)
        EI_TASKBAR_WND_NOT_SHOW_UNIT,           //Do not display network speed unit
        EI_TASKBAR_WND_NOT_SHOW_PERCENT,        //Do not display percent sign

        EI_CONFIG_DIR,                      //Directory of configuration files
    };

    /**
     * @brief   Called by the host app to pass additional info to the plugin.
     * @param   ExtendedInfoIndex index Info index identifying the data passed to the plugin
     * @param   const wchar_t* data Data passed in
     * @return  void
     */
    virtual void OnExtenedInfo(ExtendedInfoIndex index, const wchar_t* data) {}

    /**
     * @brief   Gets the plugin icon in HICON format.
     */
    virtual void* GetPluginIcon() { return nullptr; }

    /**
     * @brief   Gets the number of plugin commands.
     * @return  int Number of plugin commands
     */
    virtual int GetCommandCount() { return 0; }

    /**
     * @brief   Gets a plugin command name.
     * @param   int command_index Plugin command index (0-based, less than GetCommandCount())
     * @return  wchar_t* Plugin command name
     */
    virtual const wchar_t* GetCommandName(int command_index) { return nullptr; }

    /**
     * @brief   Gets a plugin command icon.
     * @param   int command_index Plugin command index (0-based, less than GetCommandCount())
     * @return  void* Plugin command icon in HICON format
     */
    virtual void* GetCommandIcon(int command_index) { return nullptr; }

    /**
     * @brief   Called by the framework when executing a plugin command.
     * @param   int command_index Plugin command index (0-based, less than GetCommandCount())
     * @param   void* hWnd Handle to the window that sent this command
     * @param   void* para Reserved parameter
     */
    virtual void OnPluginCommand(int command_index, void* hWnd, void* para) {}

    /**
    * @brief   Gets whether a plugin command is checked.
    * @param   int command_index Plugin command index (0-based, less than GetCommandCount())
    * @return  1: checked; 0: unchecked
    */
    virtual int IsCommandChecked(int command_index) { return false; }

    /**
     * @brief   Initializes the plugin.
     * @detail  Called when the plugin is loaded, passing a pointer to IMetricsMonitor. The plugin may save it to call IMetricsMonitor functions.
     * @param   pApp
     */
    virtual void OnInitialize(IMetricsMonitor* pApp) {}
};


///////////////////////////////////////////////////////////////////////////////////////////////////////
//Main application interface
class IMetricsMonitor
{
public:
    /**
     * @brief   Gets the version of this interface.
     * @attention Plugins must check the interface version before calling functions on IMetricsMonitor.
     * @return  int
     */
    virtual int GetAPIVersion() = 0;

    /**
     * @brief   Gets the MetricsMonitor version.
     * @return  const wchar_t*
     */
    virtual const wchar_t* GetVersion() = 0;

    /** All host app monitoring info */
    enum MonitorItem
    {
        MI_UP,                  /**< Upload speed */
        MI_DOWN,                /**< Download speed */
        MI_CPU,                 /**< CPU usage */
        MI_MEMORY,              /**< Memory usage */
        MI_GPU_USAGE,           /**< GPU usage */
        MI_CPU_TEMP,            /**< CPU temperature */
        MI_GPU_TEMP,            /**< GPU temperature */
        MI_HDD_TEMP,            /**< Disk temperature */
        MI_MAIN_BOARD_TEMP,     /**< Motherboard temperature */
        MI_HDD_USAGE,           /**< Disk usage */
        MI_CPU_FREQ,            /**< CPU frequency */
        MI_TODAY_UP_TRAFFIC,    /**< Today's upload traffic */
        MI_TODAY_DOWN_TRAFFIC   /**< Today's download traffic */
    };

    /**
     * @brief   Gets a host monitoring metric value.
     *          (ITMPlugin::OnMonitorInfo will be deprecated)
     * @param   item Monitoring metric item to retrieve
     * @return  Retrieved monitoring info
     */
    virtual double GetMonitorValue(MonitorItem item) = 0;

    /**
     * @brief   Gets a host monitoring metric value as a string.
     * @param   item Monitoring metric item to retrieve
     * @param   is_main_window Whether this is the main window's value
     * @return  Retrieved monitoring info
     */
    virtual const wchar_t* GetMonitorValueString(MonitorItem item, int is_main_window = false) = 0;

    /**
     * @brief   Displays a notification message.
     * @param   strMsg Notification message to display
     */
    virtual void ShowNotifyMessage(const wchar_t* strMsg) = 0;

    /**
     * @brief   Gets the current language ID.
     * @return  Current host app language ID
     */
    virtual unsigned short GetLanguageId() const = 0;

    /**
     * @brief   Gets the configuration file directory.
     * @return  Configuration file directory
     */
    virtual const wchar_t* GetPluginConfigDir() const = 0;

    /** Host app DPI type */
    enum DPIType
    {
        DPI_MAIN_WND,   /**< Main window DPI */
        DPI_TASKBAR     /**< Taskbar window DPI */
    };

    /**
     * @brief   Gets the host app DPI.
     * @return  Host app DPI
     */
    virtual int GetDPI(DPIType type) const = 0;

    /**
     * @brief   Gets the current system theme color.
     * @return  COLORREF format color value
     */
    virtual unsigned int GetThemeColor() const = 0;

    /**
     * @brief   Gets a string resource for the current language.
     * @param   str_id String resource ID
     * @param   str_section Section name of the string resource in the INI file
     * @return 
     */
    virtual const wchar_t* GetStringRes(const wchar_t* key, const wchar_t* section) = 0;

    /**
     * @brief   Gets the main window handle.
     * @return  
     */
    virtual void* GetMainWindowHwnd() = 0;

    /**
     * @brief   Gets the taskbar window handle. Returns null when the taskbar window is hidden.
     * @return  
     */
    virtual void* GetTaskbarWindowHwnd() = 0;

    /**
     * API Version
     *      1       Added GetMainWindowHwnd and GetTaskbarWindowHwnd functions
     */
};


//Plugin drawing interface
class IPluginDrawer
{
public:
    /**
     * @brief   Gets the version of this interface.
     * @return  int
     */
    virtual int GetAPIVersion() = 0;

    // Stretch mode
    enum StretchMode
    {
        STRETCH,    /**< Stretch: may change aspect ratio */
        FILL,       /**< Fill: preserves aspect ratio and crops the longer edge */
        FIT         /**< Fit: preserves aspect ratio without cropping */
    };

    //Alignment
    enum Alignment
    {
        LEFT,       /**< Left-aligned */
        RIGHT,      /**< Right-aligned */
        CENTER,     /**< Centered */
    };

    /**
     * @brief   Draws text within the specified rectangle.
     * @param   x Left coordinate of the rectangle
     * @param   y Top coordinate of the rectangle
     * @param   w Width of the rectangle
     * @param   h Height of the rectangle
     * @param   lpszString Text to draw
     * @param   color Text color in 0xBBGGRR format
     * @param   align Text alignment
     * @param   multi_line Whether to display multiple lines
     * @param   alpha Opacity, 0~255
     */
    virtual void DrawWindowText(int x, int y, int w, int h, const wchar_t* lpszString, unsigned long color, Alignment align = Alignment::LEFT, bool multi_line = false, unsigned char alpha = 255) = 0;

    /**
     * @brief   Sets the drawing clip region.
     * @param   x Left coordinate of the rectangle
     * @param   y Top coordinate of the rectangle
     * @param   w Width of the rectangle
     * @param   h Height of the rectangle
     */
    virtual void SetDrawRect(int x, int y, int w, int h) = 0;

    /**
     * @brief   Fills a rectangle with a solid color.
     * @param   x Left coordinate of the rectangle
     * @param   y Top coordinate of the rectangle
     * @param   w Width of the rectangle
     * @param   h Height of the rectangle
     * @param   color Fill color in 0xBBGGRR format
     * @param   alpha Opacity, 0~255
     */
    virtual void FillRect(int x, int y, int w, int h, unsigned long color, unsigned char alpha = 255) = 0;
    
    /**
     * @brief   Draws a rectangle border.
     * @param   x Left coordinate of the rectangle
     * @param   y Top coordinate of the rectangle
     * @param   w Width of the rectangle
     * @param   h Height of the rectangle
     * @param   color Border color in 0xBBGGRR format
     * @param   width Border line width
     * @param   dot_line Whether to draw a dashed/dotted line
     * @param   alpha Opacity, 0~255
     * @param   radius Corner radius (0 for sharp corners)
     */
    virtual void DrawRectOutLine(int x, int y, int w, int h, unsigned long color, int width = 1, bool dot_line = false, unsigned char alpha = 255, int radius = 0) = 0;

    /**
     * @brief   Draws a bitmap.
     * @param   hbitmap Bitmap handle
     * @param   x Left coordinate of the rectangle
     * @param   y Top coordinate of the rectangle
     * @param   w Width of the rectangle
     * @param   h Height of the rectangle
     * @param   stretch_mode Drawing stretch mode
     * @param   alpha Opacity, 0~255
     */
    virtual void DrawBitmap(void* hbitmap, int x, int y, int w, int h, StretchMode stretch_mode = StretchMode::STRETCH, unsigned char alpha = 255) = 0;

    /**
     * @brief Draws an icon.
     * @param hIcon Icon handle
     * @param   x Left coordinate of the rectangle
     * @param   y Top coordinate of the rectangle
     * @param   w Width of the rectangle
     * @param   h Height of the rectangle
     */
    virtual void DrawIcon(void* hIcon, int x, int y, int w, int h) = 0;

    /**
     * @brief   Computes the width and height of a string.
     * @param   lpszString String
     * @param[out]  w Width of the string
     * @param[out]  h Height of the string
     */
    virtual void GetTextExtent(const wchar_t* lpszString, int& w, int& h) = 0;

    /**
     * @brief   Draws a line segment.
     * @param   x1 x-coordinate of the 1st point
     * @param   y1 y-coordinate of the 1st point
     * @param   x2 x-coordinate of the 2nd point
     * @param   y2 y-coordinate of the 2nd point
     * @param   color Color
     * @param   alpha Opacity
     */
    virtual void DrawLine(int x1, int y1, int x2, int y2, unsigned long color, int width = 1, bool dot_line = false, unsigned char alpha = 255) = 0;

    /**
     * @brief   Gets the GDI drawing handle.
     * @return  HDC handle
     */
    virtual void* GetHDC() = 0;
};


/*
* Note: The plugin DLL must export the following functions
* ITMPlugin* TMPluginGetInstance();
*   The function returns a pointer to an object implementing the ITMPlugin interface.
*   This object should normally be global or static and must not be freed before the program exits.
*/


/*
* Changelog:
* ITMPlugin
* -------------------------------------------------------------------------
* API version |                       Changes
* -------------------------------------------------------------------------
*     1       | Initial version
* -------------------------------------------------------------------------
*     2       | Added ITMPlugin::GetTooltipInfo function
* -------------------------------------------------------------------------
*     3       | Added IPluginItem::GetItemWidthEx, IPluginItem::OnMouseEvent functions
* -------------------------------------------------------------------------
*     4       | Added IPluginItem::OnKeboardEvent and IPluginItem::OnItemInfo functions
* -------------------------------------------------------------------------
*     5       | Added ITMPlugin::GetCommandName, ITMPlugin::GetCommandIcon, and ITMPlugin::OnPluginCommand functions
* -------------------------------------------------------------------------
*     6       | Added IPluginItem::GetResourceUsageGraphType and IPluginItem::GetResourceUsageGraphValue functions
* -------------------------------------------------------------------------
*     7       | Added ITMPlugin::OnInitialize function
* -------------------------------------------------------------------------
*     8       | Added IPluginItem::DrawItemEx, IPluginItem::IsDoubleLineExclusive functions
* -------------------------------------------------------------------------
*/
