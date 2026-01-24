/**
 * @file TooltipWindow.h
 * @brief Custom tooltip window implementation
 *
 * This file contains the TooltipWindow class which provides a custom
 * tooltip window for displaying help text when hovering over UI elements.
 */

#pragma once
#include <Windows.h>
#include <string>

/**
 * @class TooltipWindow
 * @brief Custom tooltip window for displaying hover help text
 *
 * TooltipWindow provides a lightweight popup window for showing
 * tooltip text when the user hovers over UI controls. Unlike the
 * standard Windows tooltip control, this implementation:
 * - Uses custom rendering for consistent appearance
 * - Can be positioned above or below the target point
 * - Automatically sizes to fit the text content
 *
 * Usage:
 * 1. Create the tooltip window with create()
 * 2. Call show() when the mouse enters a control
 * 3. Call hide() when the mouse leaves
 *
 * @note The tooltip window is a top-level window (WS_POPUP) that
 *       stays above other windows.
 *
 * @see TransportBar
 */
class TooltipWindow {
public:
    /**
     * @brief Constructs an uninitialized tooltip window
     */
    TooltipWindow();

    /**
     * @brief Destroys the tooltip window
     */
    ~TooltipWindow();

    /**
     * @brief Creates the tooltip window
     *
     * Creates the underlying Windows popup window. Must be called
     * before show() or hide().
     *
     * @param parent Parent window handle
     * @return true if creation succeeded
     */
    bool create(HWND parent);

    /**
     * @brief Shows the tooltip at a screen position
     *
     * Displays the tooltip with the specified text, positioning it
     * relative to the given screen coordinates.
     *
     * @param text The tooltip text to display
     * @param screenX X position in screen coordinates
     * @param screenY Y position in screen coordinates
     * @param positionAbove If true, tooltip appears above the point;
     *                      if false, appears below
     */
    void show(const std::wstring& text, int screenX, int screenY, bool positionAbove = true);

    /**
     * @brief Hides the tooltip
     */
    void hide();

private:
    /**
     * @brief Window procedure for the tooltip window
     */
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    /**
     * @brief Renders the tooltip content
     */
    void render();

    /**
     * @brief Calculates and updates the window size for the text
     * @param text The text to measure
     */
    void updateSize(const std::wstring& text);

    HWND m_hwnd = nullptr;          ///< Tooltip window handle
    HWND m_parent = nullptr;        ///< Parent window handle
    std::wstring m_text;            ///< Current tooltip text
    int m_width = 0;                ///< Window width in pixels
    int m_height = 0;               ///< Window height in pixels

    static bool s_classRegistered; ///< Window class registration flag
};
