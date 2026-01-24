/**
 * @file D2DWindow.h
 * @brief Base class for Direct2D-rendered windows
 *
 * This file contains the D2DWindow abstract base class which provides
 * common functionality for all Direct2D-based windows in the application,
 * including the Color struct and DAWColors namespace for consistent styling.
 */

#pragma once
#include <Windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <string>

/**
 * @struct Color
 * @brief RGBA color representation with Direct2D conversion support
 *
 * Provides a convenient way to work with colors, supporting construction
 * from floating-point RGBA values, 32-bit ARGB integers, or 8-bit RGB values.
 *
 * @example
 * @code
 * Color red(1.0f, 0.0f, 0.0f);           // From floats
 * Color blue(0xFF0000FF);                 // From ARGB integer
 * Color green = Color::fromRGB(0, 255, 0); // From RGB bytes
 * @endcode
 */
struct Color {
    float r;    ///< Red component (0.0 to 1.0)
    float g;    ///< Green component (0.0 to 1.0)
    float b;    ///< Blue component (0.0 to 1.0)
    float a;    ///< Alpha component (0.0 = transparent, 1.0 = opaque)

    /**
     * @brief Constructs a color from floating-point RGBA values
     * @param r Red component (0.0 to 1.0)
     * @param g Green component (0.0 to 1.0)
     * @param b Blue component (0.0 to 1.0)
     * @param a Alpha component (0.0 to 1.0, default 1.0)
     */
    Color(float r = 0, float g = 0, float b = 0, float a = 1)
        : r(r), g(g), b(b), a(a) {}

    /**
     * @brief Constructs a color from a 32-bit ARGB integer
     * @param argb Color value in 0xAARRGGBB format
     */
    Color(uint32_t argb) {
        a = ((argb >> 24) & 0xFF) / 255.0f;
        r = ((argb >> 16) & 0xFF) / 255.0f;
        g = ((argb >> 8) & 0xFF) / 255.0f;
        b = (argb & 0xFF) / 255.0f;
    }

    /**
     * @brief Converts to Direct2D color format
     * @return D2D1_COLOR_F structure for use with Direct2D
     */
    D2D1_COLOR_F toD2D() const {
        return D2D1::ColorF(r, g, b, a);
    }

    /**
     * @brief Creates a color from 8-bit RGB values
     * @param r Red component (0 to 255)
     * @param g Green component (0 to 255)
     * @param b Blue component (0 to 255)
     * @param a Alpha component (0 to 255, default 255)
     * @return Color object
     */
    static Color fromRGB(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255) {
        return Color(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
    }
};

/**
 * @namespace DAWColors
 * @brief Predefined color palette for consistent DAW-style UI appearance
 *
 * Contains color constants used throughout the application to maintain
 * a consistent dark theme typical of digital audio workstation software.
 */
namespace DAWColors {
    const Color Background(0.12f, 0.12f, 0.14f);      ///< Main background color
    const Color TrackBackground(0.16f, 0.16f, 0.18f); ///< Track area background
    const Color TrackHeader(0.20f, 0.20f, 0.22f);     ///< Track header panel color
    const Color Timeline(0.10f, 0.10f, 0.12f);        ///< Timeline ruler background
    const Color TimelineText(0.6f, 0.6f, 0.6f);       ///< Timeline text color
    const Color GridLine(0.25f, 0.25f, 0.28f);        ///< Minor grid line color
    const Color GridLineMajor(0.35f, 0.35f, 0.38f);   ///< Major grid line color
    const Color Playhead(1.0f, 0.3f, 0.3f);           ///< Playhead indicator color
    const Color Selection(0.3f, 0.5f, 0.8f, 0.3f);    ///< Selection highlight color
    const Color Waveform(0.4f, 0.7f, 0.9f);           ///< Waveform display color
    const Color WaveformPeak(0.5f, 0.8f, 1.0f);       ///< Waveform peak color
    const Color ButtonNormal(0.25f, 0.25f, 0.28f);    ///< Button normal state
    const Color ButtonHover(0.35f, 0.35f, 0.38f);     ///< Button hover state
    const Color ButtonPressed(0.2f, 0.2f, 0.22f);     ///< Button pressed state
    const Color TextPrimary(0.9f, 0.9f, 0.9f);        ///< Primary text color
    const Color TextSecondary(0.6f, 0.6f, 0.6f);      ///< Secondary text color
    const Color Transport(0.14f, 0.14f, 0.16f);       ///< Transport bar background
}

/**
 * @class D2DWindow
 * @brief Abstract base class for Direct2D-rendered windows
 *
 * D2DWindow provides a foundation for creating hardware-accelerated
 * 2D graphics windows using Direct2D and DirectWrite. It handles:
 * - Window creation and message processing
 * - Direct2D render target and resource management
 * - DPI-aware coordinate conversion
 * - Common drawing operations
 *
 * Derived classes must implement the onRender() method to perform
 * custom rendering. Optional virtual methods allow handling of
 * mouse, keyboard, and other events.
 *
 * @note This class uses device-independent pixels (DIPs) internally.
 *       Physical pixel coordinates from Windows messages are automatically
 *       converted to DIPs.
 *
 * @see TimelineView, TransportBar, SpectrumWindow, MixerWindow
 */
class D2DWindow {
public:
    /**
     * @brief Virtual destructor for proper cleanup of derived classes
     */
    virtual ~D2DWindow();

    /**
     * @brief Creates the window and initializes Direct2D resources
     *
     * @param parent Parent window handle (or nullptr for top-level window)
     * @param x Initial X position in pixels
     * @param y Initial Y position in pixels
     * @param width Initial width in pixels
     * @param height Initial height in pixels
     * @param className Custom window class name (nullptr for auto-generated)
     * @return true if window was created successfully
     */
    bool create(HWND parent, int x, int y, int width, int height,
                const wchar_t* className = nullptr);

    /**
     * @brief Gets the native window handle
     * @return HWND of this window
     */
    HWND getHWND() const { return m_hwnd; }

    /**
     * @brief Gets the window width in DIPs
     * @return Width in device-independent pixels
     */
    int getWidth() const { return m_width; }

    /**
     * @brief Gets the window height in DIPs
     * @return Height in device-independent pixels
     */
    int getHeight() const { return m_height; }

    /**
     * @brief Requests a window repaint
     *
     * Invalidates the window's client area, causing WM_PAINT to be sent.
     */
    void invalidate();

protected:
    /** @name Virtual Event Handlers
     *  Override these methods in derived classes to handle events
     */
    ///@{

    /**
     * @brief Called to render the window contents (pure virtual)
     * @param rt Direct2D render target to draw on
     */
    virtual void onRender(ID2D1RenderTarget* rt) = 0;

    /**
     * @brief Called when the window is resized
     * @param width New width in DIPs
     * @param height New height in DIPs
     */
    virtual void onResize(int width, int height) {}

    /**
     * @brief Called when a mouse button is pressed
     * @param x Mouse X position in DIPs
     * @param y Mouse Y position in DIPs
     * @param button Button index (0=left, 1=right, 2=middle)
     */
    virtual void onMouseDown(int x, int y, int button) {}

    /**
     * @brief Called when a mouse button is released
     * @param x Mouse X position in DIPs
     * @param y Mouse Y position in DIPs
     * @param button Button index (0=left, 1=right, 2=middle)
     */
    virtual void onMouseUp(int x, int y, int button) {}

    /**
     * @brief Called when the mouse moves
     * @param x Mouse X position in DIPs
     * @param y Mouse Y position in DIPs
     */
    virtual void onMouseMove(int x, int y) {}

    /**
     * @brief Called when the mouse leaves the window
     */
    virtual void onMouseLeave() {}

    /**
     * @brief Called when the mouse wheel is scrolled
     * @param x Mouse X position in DIPs
     * @param y Mouse Y position in DIPs
     * @param delta Scroll amount (positive = up, negative = down)
     */
    virtual void onMouseWheel(int x, int y, int delta) {}

    /**
     * @brief Called on mouse double-click
     * @param x Mouse X position in DIPs
     * @param y Mouse Y position in DIPs
     * @param button Button index (0=left, 1=right, 2=middle)
     */
    virtual void onDoubleClick(int x, int y, int button) {}

    /**
     * @brief Called when a key is pressed
     * @param vkey Virtual key code
     */
    virtual void onKeyDown(int vkey) {}

    /**
     * @brief Called when a key is released
     * @param vkey Virtual key code
     */
    virtual void onKeyUp(int vkey) {}

    /**
     * @brief Called for horizontal scrollbar messages
     * @param scrollBar Handle to the scrollbar control
     * @param request Scroll request type (SB_xxx)
     * @param pos Scroll position
     */
    virtual void onHScroll(HWND scrollBar, int request, int pos) {}

    /**
     * @brief Called for timer messages
     * @param timerId ID of the timer that fired
     */
    virtual void onTimer(UINT_PTR timerId) {}

    /**
     * @brief Called when the window is being closed
     * @return true to hide the window instead of destroying it
     */
    virtual bool onClose() { return false; }
    ///@}

    /** @name Resource Management */
    ///@{

    /**
     * @brief Creates device-dependent resources (render target, brushes)
     * @return true if resources were created successfully
     */
    bool createDeviceResources();

    /**
     * @brief Releases device-dependent resources
     */
    void discardDeviceResources();
    ///@}

    /** @name Resource Accessors */
    ///@{
    ID2D1HwndRenderTarget* getRenderTarget() { return m_renderTarget; }
    ID2D1SolidColorBrush* getBrush() { return m_brush; }
    IDWriteTextFormat* getTextFormat() { return m_textFormat; }
    ///@}

    /** @name Drawing Helpers
     *  Convenience methods for common drawing operations
     */
    ///@{

    /**
     * @brief Draws text at the specified position
     * @param text The text to draw
     * @param x X position in DIPs
     * @param y Y position in DIPs
     * @param color Text color
     * @param maxWidth Maximum width (0 for unlimited)
     * @param maxHeight Maximum height (0 for unlimited)
     */
    void drawText(const std::wstring& text, float x, float y,
                  const Color& color, float maxWidth = 0, float maxHeight = 0);

    /**
     * @brief Fills a rectangle with a solid color
     * @param x Left edge in DIPs
     * @param y Top edge in DIPs
     * @param w Width in DIPs
     * @param h Height in DIPs
     * @param color Fill color
     */
    void fillRect(float x, float y, float w, float h, const Color& color);

    /**
     * @brief Draws a rectangle outline
     * @param x Left edge in DIPs
     * @param y Top edge in DIPs
     * @param w Width in DIPs
     * @param h Height in DIPs
     * @param color Stroke color
     * @param strokeWidth Line width in DIPs
     */
    void drawRect(float x, float y, float w, float h, const Color& color, float strokeWidth = 1.0f);

    /**
     * @brief Draws a line between two points
     * @param x1 Start X in DIPs
     * @param y1 Start Y in DIPs
     * @param x2 End X in DIPs
     * @param y2 End Y in DIPs
     * @param color Line color
     * @param strokeWidth Line width in DIPs
     */
    void drawLine(float x1, float y1, float x2, float y2, const Color& color, float strokeWidth = 1.0f);
    ///@}

    /** @name DPI Conversion
     *  Methods for converting between physical pixels and DIPs
     */
    ///@{

    /**
     * @brief Converts physical pixels to DIPs (X axis)
     * @param pixels Physical pixel value
     * @return Equivalent value in device-independent pixels
     */
    float pixelsToDipsX(int pixels) const { return pixels / m_dpiScaleX; }

    /**
     * @brief Converts physical pixels to DIPs (Y axis)
     * @param pixels Physical pixel value
     * @return Equivalent value in device-independent pixels
     */
    float pixelsToDipsY(int pixels) const { return pixels / m_dpiScaleY; }

    /**
     * @brief Converts DIPs to physical pixels (X axis)
     * @param dips Device-independent pixel value
     * @return Equivalent value in physical pixels
     */
    float dipsToPixelsX(float dips) const { return dips * m_dpiScaleX; }

    /**
     * @brief Converts DIPs to physical pixels (Y axis)
     * @param dips Device-independent pixel value
     * @return Equivalent value in physical pixels
     */
    float dipsToPixelsY(float dips) const { return dips * m_dpiScaleY; }
    ///@}

private:
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
    static int s_windowCount;           ///< Counter for generating unique class names

    void updateDpiScale();              ///< Updates DPI scale factors

    HWND m_hwnd = nullptr;              ///< Native window handle
    int m_width = 0;                    ///< Width in DIPs
    int m_height = 0;                   ///< Height in DIPs

    float m_dpiScaleX = 1.0f;           ///< Horizontal DPI scale (DPI / 96.0)
    float m_dpiScaleY = 1.0f;           ///< Vertical DPI scale (DPI / 96.0)

    ID2D1HwndRenderTarget* m_renderTarget = nullptr;  ///< Direct2D render target
    ID2D1SolidColorBrush* m_brush = nullptr;          ///< Reusable brush for drawing
    IDWriteTextFormat* m_textFormat = nullptr;        ///< Default text format
    IDWriteTextFormat* m_textFormatSmall = nullptr;   ///< Small text format
};
