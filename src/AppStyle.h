#pragma once
#include <QString>

// ---------------------------------------------------------------------------
// Color tokens
// ---------------------------------------------------------------------------
namespace Color {
    constexpr auto BgWindow      = "#F8F9FC";
    constexpr auto BgPanel       = "#FFFFFF";
    constexpr auto BgSidebar     = "#1E1E2E";
    constexpr auto BgInput       = "#FAFAFA";
    constexpr auto BgInputFocus  = "#FFFFFF";
    constexpr auto BgTabInactive = "#E4E4E7";
    constexpr auto BgTabHover    = "#D4D4D8";
    constexpr auto BgRowAmber    = "#FEF3C7";
    constexpr auto BgTableHeader = "#F4F4F5";

    constexpr auto Primary       = "#7C3AED";
    constexpr auto PrimaryHover  = "#6D28D9";
    constexpr auto PrimaryPress  = "#5B21B6";
    constexpr auto PrimaryLight  = "#A78BFA";  // disabled

    constexpr auto TextPrimary   = "#18181B";
    constexpr auto TextSecondary = "#71717A";
    constexpr auto TextSidebar   = "#E4E4E7";
    constexpr auto TextSidebarDim= "#A1A1AA";
    constexpr auto TextAmber     = "#D97706";
    constexpr auto TextSuccess   = "#16A34A";
    constexpr auto TextError     = "#DC2626";

    constexpr auto Border        = "#E4E4E7";
    constexpr auto BorderInput   = "#D4D4D8";
    constexpr auto BorderError   = "#DC2626";

    constexpr auto SidebarHover  = "#2D2D44";
    constexpr auto SidebarSelect = "#7C3AED";
}

// ---------------------------------------------------------------------------
// Global application stylesheet (set once on QApplication)
// ---------------------------------------------------------------------------
inline QString globalStyleSheet()
{
    return QString(R"(
/* ── Window & panels ─────────────────────────────────────────── */
QMainWindow, QWidget#central {
    background: %1;
}

/* ── Input controls ──────────────────────────────────────────── */
QLineEdit {
    border: 1px solid %2;
    border-radius: 4px;
    padding: 4px 8px;
    background: %3;
    color: %4;
    font-size: 10pt;
}
QLineEdit:focus {
    border: 1px solid %5;
    background: %6;
}
QLineEdit:disabled {
    background: %7;
    color: %8;
}

QComboBox {
    border: 1px solid %2;
    border-radius: 4px;
    padding: 4px 8px;
    background: %3;
    color: %4;
    font-size: 10pt;
}
QComboBox:focus {
    border: 1px solid %5;
}
QComboBox::drop-down {
    border: none;
    width: 20px;
}

/* ── Splitter ─────────────────────────────────────────────────── */
QSplitter::handle {
    background: %9;
}

/* ── Scrollbars ───────────────────────────────────────────────── */
QScrollBar:vertical {
    background: transparent;
    width: 6px;
    margin: 0;
}
QScrollBar::handle:vertical {
    background: %9;
    border-radius: 3px;
    min-height: 20px;
}
QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical { height: 0; }

QScrollBar:horizontal {
    background: transparent;
    height: 6px;
}
QScrollBar::handle:horizontal {
    background: %9;
    border-radius: 3px;
}
QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal { width: 0; }
)")
    .arg(Color::BgWindow)       // %1
    .arg(Color::BorderInput)    // %2
    .arg(Color::BgInput)        // %3
    .arg(Color::TextPrimary)    // %4
    .arg(Color::Primary)        // %5
    .arg(Color::BgInputFocus)   // %6
    .arg(Color::BgTabInactive)  // %7
    .arg(Color::TextSecondary)  // %8
    .arg(Color::Border);        // %9
}
