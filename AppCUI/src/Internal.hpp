#pragma once

#include "AppCUI.hpp"

#ifdef _WIN32
#    include <windows.h>
#    include <Shlobj.h>
#else
#    include <unistd.h>
#    include <sys/ioctl.h>
#    include <stdlib.h>
#    include <cstdlib>
#    include <fcntl.h>
#    include <errno.h>
#    include <sys/stat.h>
#endif

#include <stdio.h>
#include <iostream>
#include <set>

namespace AppCUI
{
constexpr uint32 REPAINT_STATUS_COMPUTE_POSITION = 1;
constexpr uint32 REPAINT_STATUS_DRAW             = 2;
constexpr uint32 REPAINT_STATUS_ALL              = (REPAINT_STATUS_COMPUTE_POSITION | REPAINT_STATUS_DRAW);
constexpr uint32 REPAINT_STATUS_NONE             = 0;

constexpr uint32 MAX_MODAL_CONTROLS_STACK   = 16;
constexpr uint32 MAX_COMMANDBAR_SHIFTSTATES = 8;

constexpr char NEW_LINE_CODE = 10;

namespace Internal
{
    enum class LoopStatus : uint32
    {
        Normal = 0,
        StopCurrent,
        StopApp
    };
    enum class MouseLockedObject : uint32
    {
        None = 0,
        CommandBar,
        Control
    };
    enum class SystemEventType : uint32
    {
        None = 0,
        MouseDown,
        MouseUp,
        MouseMove,
        MouseWheel,
        AppClosed,
        AppResized,
        KeyPressed,
        ShiftStateChanged,
        RequestRedraw,
    };
    struct SystemEvent
    {
        SystemEventType eventType;
        int mouseX, mouseY;
        uint32 newWidth, newHeight;
        Input::MouseButton mouseButton;
        Input::MouseWheel mouseWheel;
        Input::Key keyCode;
        char16_t unicodeCharacter;
        bool updateFrames;
    };

    struct CommandBarField
    {
        int Command, StartScreenPos, EndScreenPos;
        Input::Key KeyCode;
        string_view KeyName;
        Graphics::CharacterBuffer Name;
        uint32 ClearCommandUniqueID;
    };
    struct CommandBarFieldIndex
    {
        CommandBarField* Field;
    };
    class CommandBarController
    {
        CommandBarField Fields[MAX_COMMANDBAR_SHIFTSTATES][(uint32) Input::Key::Count];
        CommandBarFieldIndex VisibleFields[MAX_COMMANDBAR_SHIFTSTATES][(uint32) Input::Key::Count];
        int IndexesCount[MAX_COMMANDBAR_SHIFTSTATES];
        bool HasKeys[MAX_COMMANDBAR_SHIFTSTATES];

        struct
        {
            int Y, Width;
        } BarLayout;

        string_view ShiftStatus;

        Application::Config* Cfg;
        Input::Key CurrentShiftKey;
        int LastCommand;
        CommandBarField* PressedField;
        CommandBarField* HoveredField;
        uint32 ClearCommandUniqueID;
        bool RecomputeScreenPos;

        void ComputeScreenPos();
        bool CleanFieldStatus();
        CommandBarField* MousePositionToField(int x, int y);

      public:
        CommandBarController(uint32 desktopWidth, uint32 desktopHeight, Application::Config* cfg);
        void Paint(Graphics::Renderer& renderer);
        void Clear();
        void SetDesktopSize(uint32 width, uint32 height);
        bool Set(Input::Key keyCode, const ConstString& caption, int Command);
        bool SetShiftKey(Input::Key keyCode);
        bool OnMouseMove(int x, int y, bool& repaint);
        bool OnMouseDown();
        bool OnMouseUp(int& command);
        int GetCommandForKey(Input::Key keyCode);
    };

    struct MenuBarItem
    {
        Controls::Menu Mnu;
        Graphics::CharacterBuffer Name;
        Input::Key HotKey;
        uint32 HotKeyOffset;
        int X;
        MenuBarItem();
    };
    class MenuBar
    {
        static const constexpr uint32 MAX_ITEMS = 32;
        unique_ptr<MenuBarItem> Items[MAX_ITEMS];
        Application::Config* Cfg;
        Controls::Control* Parent;
        uint32 ItemsCount;
        uint32 OpenedItem;
        uint32 HoveredItem;
        uint32 Width;
        int X, Y;

        uint32 MousePositionToItem(int x, int y);
        void Open(uint32 menuIndex);

      public:
        MenuBar(Controls::Control* parent = nullptr, int x = 0, int y = 0);

        Controls::ItemHandle AddMenu(const ConstString& name);
        Controls::Menu* GetMenu(Controls::ItemHandle itemHandle);
        void RecomputePositions();
        void SetWidth(uint32 value);
        void Paint(Graphics::Renderer& renderer);
        bool OnMouseMove(int x, int y, bool& repaint);
        bool OnMousePressed(int x, int y, Input::MouseButton button);
        void Close();
        bool IsOpened();
        bool OnKeyEvent(Input::Key keyCode);
    };

    class TextControlDefaultMenu
    {
        Controls::ItemHandle itemCopy;
        Controls::ItemHandle itemCut;
        Controls::ItemHandle itemDelete;
        Controls::ItemHandle itemPaste;
        Controls::ItemHandle itemSelectAll;
        Controls::ItemHandle itemToUpper;
        Controls::ItemHandle itemToLower;
        Controls::Menu menu;

      public:
        TextControlDefaultMenu();
        ~TextControlDefaultMenu();
        void Show(Utils::Reference<Controls::Control> parent, int x, int y, bool hasSelection);

        static constexpr int TEXTCONTROL_CMD_COPY            = 1200001;
        static constexpr int TEXTCONTROL_CMD_CUT             = 1200002;
        static constexpr int TEXTCONTROL_CMD_PASTE           = 1200003;
        static constexpr int TEXTCONTROL_CMD_SELECT_ALL      = 1200004;
        static constexpr int TEXTCONTROL_CMD_DELETE_SELECTED = 1200005;
        static constexpr int TEXTCONTROL_CMD_TO_UPPER        = 1200006;
        static constexpr int TEXTCONTROL_CMD_TO_LOWER        = 1200007;
    };

    class ToolTipController
    {
        Graphics::CharacterBuffer Text;
        Application::Config* Cfg;
        Graphics::Rect TextRect;
        Graphics::Point Arrow;
        Graphics::SpecialChars ArrowChar;
        Graphics::WriteTextParams TxParams;

      public:
        Graphics::Clip ScreenClip;

        bool Visible;

      public:
        ToolTipController();
        bool Show(const ConstString& text, Graphics::Rect& objRect, int screenWidth, int screenHeight);
        void Hide();
        void Paint(Graphics::Renderer& renderer);
    };

    struct ApplicationImpl;

    // One activation of the event loop (the root loop or a modal loop); owned by whoever runs that loop.
    struct EventLoopFrame
    {
        SystemEvent evnt;
        Controls::Control* ctrl; // modal control (nullptr for the root loop)
        bool nonBlocking;        // GetSystemEvent must not block (loop driven by an external scheduler)
    };

    class AbstractTerminal
    {
      protected:
        AbstractTerminal();

      public:
        uint32 lastCursorX, lastCursorY;
        Graphics::Canvas originalScreenCanvas, screenCanvas;
        bool inited, lastCursorVisibility;
        // set by the event loop before every GetSystemEvent call: true -> return immediately (SystemEventType::None
        // when nothing is queued). Only frontends driven by an external scheduler (BrowserTerminal) read it.
        bool nonBlockingEvents = false;

        virtual bool OnInit(const Application::InitializationData& initData)  = 0;
        virtual void RestoreOriginalConsoleSettings()                         = 0;
        virtual void OnUnInit()                                               = 0;
        virtual void OnFlushToScreen()                                        = 0;
        virtual void OnFlushToScreen(const Graphics::Rect& r)                 = 0;
        virtual bool OnUpdateCursor()                                         = 0;
        virtual void GetSystemEvent(Internal::SystemEvent& evnt)              = 0;
        virtual bool IsEventAvailable()                                       = 0;
        virtual bool HasSupportFor(Application::SpecialCharacterSetType type) = 0;
        virtual void Update();

        // Clipboard (used by OS::Clipboard). The default implementation uses the clipboard of the OS (Win32 on
        // Windows, not supported on other platforms) - see OS/Clipboard/Clipboard.cpp.
        virtual bool ClipboardClear();
        virtual bool ClipboardHasText();
        virtual bool ClipboardSetText(const ConstString& text);
        virtual bool ClipboardGetText(Utils::UnicodeStringBuilder& text);

        // Host file transfer, for frontends whose file system is not the one of the user (BrowserTerminal: the
        // in-memory MEMFS of the page). The defaults report "unsupported" -> FileDialog keeps its classic layout.
        virtual bool HostFileTransferSupported();
        // Copies files picked by the user on the host into `destFolder`. `accept` is a comma separated list of
        // extensions (".txt,.log", empty = any file). `uploaded` receives the names (relative to destFolder) of the
        // files written - also when the call fails half way. Returns false (and a message in `error`) on failure; a
        // cancel by the user is a success with an empty `uploaded`.
        virtual bool UploadFromHost(
              const std::filesystem::path& destFolder,
              std::string_view accept,
              bool multiple,
              vector<std::filesystem::path>& uploaded,
              std::string& error);
        virtual bool DownloadToHost(const std::filesystem::path& file);
        // A Save file dialog returned `file` -> the frontend may export it once the application has written it
        virtual void OnSaveFileSelected(const std::filesystem::path& file);

        // A frontend that must never block its thread (BrowserTerminal) drives the ROOT event loop itself.
        // Returns false (default) -> the caller runs the classic blocking loop. A frontend that takes over calls
        // `shutdown` once the loop ends and may never return to its caller.
        virtual bool RunRootEventLoop(ApplicationImpl& app, void (*shutdown)());

        virtual ~AbstractTerminal();

        bool Init(const Application::InitializationData& initData);
        void UnInit();
    };

    namespace Config
    {
        void SetTheme(AppCUI::Application::Config& config, AppCUI::Application::ThemeType type);
        bool Save(AppCUI::Application::Config& config, const std::filesystem::path& outputFile);
        bool Load(AppCUI::Application::Config& config, const std::filesystem::path& inputFile);
        // the content of a `.theme` file
        bool SaveToString(AppCUI::Application::Config& config, std::string& output);
        bool LoadFromString(AppCUI::Application::Config& config, string_view text);
        bool LoadFromIni(AppCUI::Application::Config& config, Utils::IniObject& ini);
    }; // namespace Config

    // the settings file was written (browser frontend: the host page keeps a copy of it)
    void OnSettingsFileSaved(const std::filesystem::path& path);

    struct ApplicationImpl;
    namespace Themes
    {
        // name used for colors edited in the theme editor and kept after a restart
        constexpr string_view CUSTOM_THEME_NAME = "Custom";
        // prefix of the settings sections that hold a whole theme ([AppCUI.Theme.<Name>])
        constexpr string_view SETTINGS_SECTION_PREFIX = "AppCUI.Theme.";

        // Builds the theme `name` into `config` (only on success): a built-in theme, else the [AppCUI.Theme.<name>]
        // section of the settings, else <name>.theme from config.ThemesFolder (both over the `base` built-in theme).
        // Registered custom colors return to their registered values first. `resolvedName` receives the name to show
        // / save (canonical for built-ins).
        bool Apply(Application::Config& config,
                   string_view name,
                   Application::ThemeType base,
                   ApplicationImpl* app,
                   std::string& resolvedName);
        // Custom colors for the built-in theme config.Theme: the registered categories get their registered values (the
        // values for that theme first, see ThemeEditor::RegisterCustomColorsForTheme); the categories nobody
        // registered (left by the previous theme file) are removed.
        void ResetCustomColors(Application::Config& config, ApplicationImpl* app);
        // a theme stored in a settings section, in the format of a .theme file flattened to "<Section>.<Key>" keys
        bool SaveToSettingsSection(Application::Config& config, Utils::IniObject& settings, string_view name);
        bool LoadFromSettingsSection(Application::Config& config, Utils::IniObject& settings, string_view name);
        bool HasSettingsSection(Utils::IniObject& settings, string_view name);
        // the two theme configurations hold the same colors (custom colors included)
        bool SameColors(Application::Config& a, Application::Config& b);
        // Asks whether the theme that was just applied should be kept after a restart and, on Yes, saves it: `name`
        // when the colors are those of a known theme, else (edited colors) as the "Custom" theme. Does nothing if the
        // application does not use a settings file.
        void AskToKeepAfterRestart(Application::Config& applied, string_view name, bool edited);
        // applies `newConfig` to the application, records its name and notifies the theme listeners
        void Activate(const Application::Config& newConfig, string_view name);
        // the theme editor on the current colors; true if its changes were applied
        bool ShowEditor();
    } // namespace Themes

    struct ApplicationImpl : public Utils::PropertiesInterface
    {
        Application::Config config;
        Utils::IniObject settings;
        unique_ptr<AbstractTerminal> terminal;
        Application::FrontendType frontend;
        unique_ptr<CommandBarController> cmdBar;
        unique_ptr<MenuBar> menu;
        vector<Controls::Control*> toDelete;
        std::set<Dialogs::OnThemeChangedInterface*> themeChangedListeners;
        // values given to ThemeEditor::RegisterCustomColors (restored on every theme switch)
        std::map<std::string, Application::Config::CustomColorNameStorage> customColorDefaults;
        // values given to ThemeEditor::RegisterCustomColorsForTheme: category -> built-in theme -> colors
        std::map<std::string, std::map<Application::ThemeType, Application::Config::CustomColorNameStorage>>
              customColorThemeDefaults;
        std::string currentThemeName; // see Application::GetCurrentThemeName
        bool usesSettingsFile;        // InitializationFlags::LoadSettingsFile

        Controls::Desktop* AppDesktop;
        ToolTipController ToolTip;
        Application::CommandBar CommandBarWrapper;

        Controls::Control* ModalControlsStack[MAX_MODAL_CONTROLS_STACK];
        Controls::Control* MouseLockedControl;
        Controls::Control* MouseOverControl;
        Controls::Control* ExpandedControl;
        Controls::Menu* VisibleMenu;
        uint32 ModalControlsCount;
        LoopStatus loopStatus;
        uint32 RepaintStatus;
        MouseLockedObject mouseLockedObject;

        Application::InitializationFlags InitFlags;
        uint32 LastWindowID;
        int LastMouseX, LastMouseY;
        bool Inited;
        bool cmdBarUpdate;
        Application::SpecialCharacterSetType SpecialCharsSet;

        ApplicationImpl();
        ~ApplicationImpl() override;

        
        Application::FrontendType GetFrontendType() const;

        void Destroy();
        void ComputePositions();
        void ProcessKeyPress(Input::Key keyCode, char16_t unicodeCharacter);
        void ProcessShiftState(Input::Key ShiftState);
        void ProcessMenuMouseClick(Controls::Menu* mnu, int x, int y);
        void ProcessMenuMouseReleased(Controls::Menu* mnu, int x, int y);
        bool ProcessMenuAndCmdBarMouseMove(int x, int y);
        void OnMouseDown(int x, int y, Input::MouseButton button, Input::Key keyCode);
        void OnMouseUp(int x, int y, Input::MouseButton button, Input::Key keyCode);
        void OnMouseMove(int x, int y, Input::MouseButton button, Input::Key keyCode);
        void OnMouseWheel(int x, int y, Input::MouseWheel direction, Input::Key keyCode);
        void SendCommand(int command);
        void Terminate();

        // Pack/Expand
        void PackControl(bool redraw);
        bool ExpandControl(Controls::Control* ctrl);

        // Menu
        void CloseContextualMenu();
        void ShowContextualMenu(Controls::Menu* mnu);

        // Common implementations
        void LoadSettingsFile(Application::InitializationData& initData);
        bool Init(Application::InitializationData& initData);
        bool UnInit();
        void CheckIfAppShouldClose();
        bool ExecuteEventLoop(Controls::Control* control = nullptr, bool resetState = false);
        // ExecuteEventLoop == EnterEventLoop + while (StepEventLoop) + LeaveEventLoop; exposed separately so that a
        // frontend that cannot block (BrowserTerminal) can run the root loop one iteration at a time
        bool EnterEventLoop(EventLoopFrame& frame, bool resetState);
        bool StepEventLoop(EventLoopFrame& frame);
        void LeaveEventLoop(EventLoopFrame& frame);
        bool HasPendingWork() const;
        void Paint();
        void RaiseEvent(
              Utils::Reference<Controls::Control> control,
              Utils::Reference<Controls::Control> sourceControl,
              Controls::Event eventType,
              int controlID);
        bool SetToolTip(Utils::Reference<Controls::Control> control, const ConstString& text);
        bool SetToolTip(Utils::Reference<Controls::Control> control, const ConstString& text, int x, int y);

        void ArrangeWindows(Application::ArrangeWindowsMethod method);

        // Theme changed
        bool RegisterThemeChangeListener(Dialogs::OnThemeChangedInterface* listener);
        void RemoveThemeChangeListener(Dialogs::OnThemeChangedInterface* listener);
        void TriggerThemeChange() const;

        bool GetPropertyValue(uint32 propertyID, Utils::PropertyValue& value) override;
        bool SetPropertyValue(uint32 propertyID, const Utils::PropertyValue& value, Utils::String& error) override;
        void SetCustomPropertyValue(uint32 propertyID) override;
        bool IsPropertyValueReadOnly(uint32 propertyID) override;
        const vector<Utils::Property> GetPropertiesList() override;
        std::string_view GetCategoryNameForSerialization() const override
        {
            return "AppCUI";
        }
        bool AddCategoryBeforePropertyNameWhenSerializing() const override
        {
            return false;
        }
    };

    // loads the [AppCUI] Keyboard.Ctrl / Keyboard.Alt modifier profile (identity when missing or invalid)
    void LoadKeyboardSettings(Utils::IniSection section);
    // restores the identity modifier profile (the profile is process wide -> reset on every Init / teardown so that
    // a new application never inherits the profile of a previous one)
    void ResetKeyboardSettings();
} // namespace Internal
namespace Application
{
    Internal::ApplicationImpl* GetApplication();
}
namespace Utils
{
    struct UnicodeChar
    {
        uint16 Value;
        uint32 Length;
    };
    struct UTF8Char
    {
        uint8 Values[8];
        uint32 Length;
    };
    bool ConvertUTF8CharToUnicodeChar(const char8* p, const char8* end, UnicodeChar& result);
    bool ConvertUnicodeCharToUTF8Chat(char16 ch, UTF8Char& result);
    struct KeyValuePair
    {
        enum class Type : uint8
        {
            None,
            String,
            Number,
            Percentage
        };
        struct
        {
            const void* data;
            uint32 dataSize;
            uint64 hash;
            int32 number;
            Type type;
        } Key, Value;
    };
    class KeyValueParser
    {
        constexpr static uint32 MAX_ITEMS = 32;
        constexpr static uint32 NO_ERRORS = 0xFFFFFFFF;
        KeyValuePair items[MAX_ITEMS];
        uint32 errorPos;
        string_view errorName;
        uint32 count;

      public:
        KeyValueParser() : errorPos(NO_ERRORS), count(0)
        {
        }
        bool Parse(std::string_view text);
        bool Parse(std::u16string_view text);
        inline bool HasError() const
        {
            return errorPos != NO_ERRORS;
        }
        inline uint32 GetErrorOffset() const
        {
            return errorPos;
        }
        inline std::string_view GetErrorName() const
        {
            return errorName;
        }
        inline uint32 GetCount() const
        {
            return count;
        }
        inline const KeyValuePair& operator[](int index) const
        {
            return items[index];
        }
    };
} // namespace Utils
namespace Log
{
    void Unit(); // needed to release some alocation buffers
}
namespace Controls
{
    void UninitTextFieldDefaultMenu();
    void UninitTextAreaDefaultMenu();
    namespace ToolTip
    {
        void Hide();
        bool Show(Reference<Control> host, const ConstString& caption, int x, int y);
    }; // namespace ToolTip
} // namespace Controls
} // namespace AppCUI
