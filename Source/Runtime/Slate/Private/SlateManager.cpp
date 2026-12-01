#include "SlateManager.h"
#include "GenericPlatform/GameFramework.h"
#include "Misc/Helpers.h"
#include "GenericPlatform/PlatformApplicationMisc.h"
#include "Misc/App.h"
#include "imgui.h"
#include <std_ext.h>
#include <memory>

namespace
{
    // Windows virtual key code (same numbering as the KeyCode enum) -> ImGuiKey
    ImGuiKey ToImGuiKey( const int32_t VkCode )
    {
        if ( VkCode >= '0' && VkCode <= '9' )
            return static_cast<ImGuiKey>( ImGuiKey_0 + ( VkCode - '0' ) );
        if ( VkCode >= 'A' && VkCode <= 'Z' )
            return static_cast<ImGuiKey>( ImGuiKey_A + ( VkCode - 'A' ) );
        if ( VkCode >= 0x70 && VkCode <= 0x87 )     // F1 - F24
            return static_cast<ImGuiKey>( ImGuiKey_F1 + ( VkCode - 0x70 ) );
        if ( VkCode >= 0x60 && VkCode <= 0x69 )     // Keypad 0 - 9
            return static_cast<ImGuiKey>( ImGuiKey_Keypad0 + ( VkCode - 0x60 ) );

        switch ( static_cast<KeyCode>( VkCode ) )
        {
        case KeyCode::Tab:          return ImGuiKey_Tab;
        case KeyCode::Back:         return ImGuiKey_Backspace;
        case KeyCode::Enter:        return ImGuiKey_Enter;
        case KeyCode::Escape:       return ImGuiKey_Escape;
        case KeyCode::Space:        return ImGuiKey_Space;
        case KeyCode::PageUp:       return ImGuiKey_PageUp;
        case KeyCode::PageDown:     return ImGuiKey_PageDown;
        case KeyCode::End:          return ImGuiKey_End;
        case KeyCode::Home:         return ImGuiKey_Home;
        case KeyCode::Left:         return ImGuiKey_LeftArrow;
        case KeyCode::Up:           return ImGuiKey_UpArrow;
        case KeyCode::Right:        return ImGuiKey_RightArrow;
        case KeyCode::Down:         return ImGuiKey_DownArrow;
        case KeyCode::Insert:       return ImGuiKey_Insert;
        case KeyCode::Delete:       return ImGuiKey_Delete;
        case KeyCode::PrintScreen:  return ImGuiKey_PrintScreen;
        case KeyCode::ShiftKey:     return ImGuiKey_LeftShift;
        case KeyCode::ControlKey:   return ImGuiKey_LeftCtrl;
        case KeyCode::AltKey:       return ImGuiKey_LeftAlt;
        case KeyCode::LShiftKey:    return ImGuiKey_LeftShift;
        case KeyCode::RShiftKey:    return ImGuiKey_RightShift;
        case KeyCode::LControlKey:  return ImGuiKey_LeftCtrl;
        case KeyCode::RControlKey:  return ImGuiKey_RightCtrl;
        case KeyCode::LMenu:        return ImGuiKey_LeftAlt;
        case KeyCode::RMenu:        return ImGuiKey_RightAlt;
        case KeyCode::LWin:         return ImGuiKey_LeftSuper;
        case KeyCode::RWin:         return ImGuiKey_RightSuper;
        case KeyCode::Oem1:         return ImGuiKey_Semicolon;
        case KeyCode::OemPlus:      return ImGuiKey_Equal;
        case KeyCode::OemComma:     return ImGuiKey_Comma;
        case KeyCode::OemMinus:     return ImGuiKey_Minus;
        case KeyCode::OemPeriod:    return ImGuiKey_Period;
        case KeyCode::Oem2:         return ImGuiKey_Slash;
        case KeyCode::Oem3:         return ImGuiKey_GraveAccent;
        case KeyCode::Oem4:         return ImGuiKey_LeftBracket;
        case KeyCode::Oem5:         return ImGuiKey_Backslash;
        case KeyCode::Oem6:         return ImGuiKey_RightBracket;
        case KeyCode::Oem7:         return ImGuiKey_Apostrophe;
        case KeyCode::Oem102:       return ImGuiKey_Oem102;
        default:                    return ImGuiKey_None;
        }
    }
}

FSlateManager::~FSlateManager()
{
}
std::shared_ptr< FSlateManager> FSlateManager::Create()
{
    auto pSlateManager = std::make_shared<FSlateManager>();
    pSlateManager->m_GenericApplication.reset(FPlatformApplicationMisc::CreateApplication());
    pSlateManager->m_GenericApplication->SetMessageHandler(pSlateManager);
    return pSlateManager;
}


FSlateManager::FSlateManager()
{
}

void FSlateManager::AddToView(std::shared_ptr<SWindow> window)
{

    std::shared_ptr <FGenericWindow> platformWindow= m_GenericApplication->MakeWindow();

    std::shared_ptr< GenericWindowDefinition > Definition = std::make_shared< GenericWindowDefinition>();

    //Definition->Type = window->GetType();

    //const FVector2D Size = window->GetInitialDesiredSizeInScreen();
    Definition->WidthDesiredOnScreen = window->ClientSize.x;
    Definition->HeightDesiredOnScreen = window->ClientSize.y;

    //const FVector2D Position = window->GetInitialDesiredPositionInScreen();
    Definition->XDesiredPositionOnScreen = window->ScreenPosition.x;
    Definition->YDesiredPositionOnScreen = window->ScreenPosition.y;

    //Definition->HasOSWindowBorder = InSlateWindow->HasOSWindowBorder();
    //Definition->TransparencySupport = InSlateWindow->GetTransparencySupport();
    //Definition->AppearsInTaskbar = InSlateWindow->AppearsInTaskbar();
    //Definition->IsTopmostWindow = InSlateWindow->IsTopmostWindow();
    //Definition->AcceptsInput = InSlateWindow->AcceptsInput();
    //Definition->ActivationPolicy = InSlateWindow->ActivationPolicy();
    //Definition->FocusWhenFirstShown = InSlateWindow->IsFocusedInitially();

    //Definition->HasCloseButton = InSlateWindow->HasCloseBox();
    //Definition->SupportsMinimize = InSlateWindow->HasMinimizeBox();
    //Definition->SupportsMaximize = InSlateWindow->HasMaximizeBox();

    //Definition->IsModalWindow = InSlateWindow->IsModalWindow();
    //Definition->IsRegularWindow = InSlateWindow->IsRegularWindow();
    //Definition->HasSizingFrame = InSlateWindow->HasSizingFrame();
    //Definition->SizeWillChangeOften = InSlateWindow->SizeWillChangeOften();
    //Definition->ShouldPreserveAspectRatio = InSlateWindow->ShouldPreserveAspectRatio();
    //Definition->ExpectedMaxWidth = InSlateWindow->GetExpectedMaxWidth();
    //Definition->ExpectedMaxHeight = InSlateWindow->GetExpectedMaxHeight();

    Definition->Title = window->WindowTitle;
    //Definition->Opacity = InSlateWindow->GetOpacity();
    //Definition->CornerRadius = InSlateWindow->GetCornerRadius();

    //Definition->SizeLimits = InSlateWindow->GetSizeLimits();

    m_GenericApplication->InitializeWindow(platformWindow, Definition, nullptr, false);
    window->SetPlatformWindow(platformWindow);

    Windows.push_back(window);
}

bool FSlateManager::OnKeyChar(const char Character, const bool IsRepeat)
{
    if (ImGui::GetCurrentContext() != NULL) {
        ImGuiIO& io = ImGui::GetIO();
        io.AddInputCharacterUTF16((unsigned short)Character);
    }

    return false;
}

bool FSlateManager::OnKeyDown(const int32_t KeyCode, const uint32_t CharacterCode, const bool IsRepeat)
{
    if (ImGui::GetCurrentContext() != NULL) {
        ImGuiIO& io = ImGui::GetIO();
        const ImGuiKey Key = ToImGuiKey(KeyCode);
        if (Key != ImGuiKey_None)
            io.AddKeyEvent(Key, true);
    }
    return false;
}

bool FSlateManager::OnKeyUp(const int32_t KeyCode, const uint32_t CharacterCode, const bool IsRepeat)
{
    if (ImGui::GetCurrentContext() != NULL) {
        ImGuiIO& io = ImGui::GetIO();
        const ImGuiKey Key = ToImGuiKey(KeyCode);
        if (Key != ImGuiKey_None)
            io.AddKeyEvent(Key, false);
    }

    return false;
}

bool FSlateManager::OnMouseDown(const std::shared_ptr<FGenericWindow>& Window, const EMouseButton Button)
{
    return OnMouseDown(Window, Button, GetGenericApplication()->GetDeviceInputManager()->GetCursorPosition());
}

bool FSlateManager::OnMouseDown(const std::shared_ptr<FGenericWindow>& Window, const EMouseButton Button, const glm::vec2 CursorPos)
{
    if (ImGui::GetCurrentContext() != NULL) {
        ImGuiIO& io = ImGui::GetIO();
        io.MouseDown[std::to_underlying<EMouseButton>(Button)] = true;
    }
    

    return false;
}

bool FSlateManager::OnMouseUp(const EMouseButton Button)
{
    return OnMouseUp(Button, GetGenericApplication()->GetDeviceInputManager()->GetCursorPosition());
}

bool FSlateManager::OnMouseUp(const EMouseButton Button, const glm::vec2 CursorPos)
{
    if (ImGui::GetCurrentContext() != NULL) {
        ImGuiIO& io = ImGui::GetIO();
        io.MouseDown[std::to_underlying<EMouseButton>(Button)] = false;
    }
    return false;
}

bool FSlateManager::OnMouseDoubleClick(const std::shared_ptr<FGenericWindow>& Window, const EMouseButton Button)
{
    return OnMouseDoubleClick(Window, Button, GetGenericApplication()->GetDeviceInputManager()->GetCursorPosition());
}

bool FSlateManager::OnMouseDoubleClick(const std::shared_ptr<FGenericWindow>& Window, const EMouseButton Button, const glm::vec2 CursorPos)
{
    if (ImGui::GetCurrentContext() != NULL) {
        ImGuiIO& io = ImGui::GetIO();
        io.MouseDown[std::to_underlying<EMouseButton>(Button)] = true;
    }
    return false;
}

bool FSlateManager::OnMouseWheel(const float Delta)
{
    return OnMouseWheel(Delta, GetGenericApplication()->GetDeviceInputManager()->GetCursorPosition());
}

bool FSlateManager::OnMouseWheel(const float Delta, const glm::vec2 CursorPos)
{
    if (ImGui::GetCurrentContext() != NULL) {
        ImGuiIO& io = ImGui::GetIO();
        io.MouseWheel += Delta;
    }
    return false;
}

bool FSlateManager::OnMouseMove()
{
    auto pos = GetGenericApplication()->GetDeviceInputManager()->GetCursorPosition();
    return OnRawMouseMove(pos.x, pos.y);
}

bool FSlateManager::OnRawMouseMove(const int32_t X, const int32_t Y)
{
    return false;
}

bool FSlateManager::OnCursorSet()
{
    return false;
}

void FSlateManager::OnOSPaint(const std::shared_ptr<FGenericWindow>& Window)
{
    const std::shared_ptr < SWindow > window= FindWindowByNative(Window);;
}

void FSlateManager::HandleDPIScaleChanged(const std::shared_ptr<FGenericWindow>& Window)
{
    ImGuiIO& io = ImGui::GetIO();
    io.FontGlobalScale = Window->GetDPIScaling();
}

void FSlateManager::OnWindowClose(const std::shared_ptr<FGenericWindow>& Window)
{
    for (auto itr = Windows.begin(); itr != Windows.end(); itr++) {
        if ((*itr)->GetNativeWindow() == Window) {
            Windows.erase(itr);
            break;
        }
    }
}

void FSlateManager::PollGameDeviceState()
{
    m_GenericApplication->PollGameDeviceState(FApp::GetDeltaTime());
}

const std::shared_ptr<SWindow> FSlateManager::FindWindowByNative(const std::shared_ptr<FGenericWindow>& Window)
{
    for (auto window : Windows) {
        std::shared_ptr<const FGenericWindow> nativewindow = window->GetNativeWindow();
        if (nativewindow == Window) {
            return window;
        }
    }
    return std::shared_ptr<SWindow>();
}
