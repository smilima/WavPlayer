/**
 * @file MixerWindow.h
 * @brief Mixer window with per-track controls
 *
 * This file contains the MixerWindow class which provides a mixing
 * console interface with channel strips for each track, featuring
 * volume faders, pan knobs, EQ controls, and VU meters.
 */

#pragma once
#include "D2DWindow.h"
#include "Track.h"
#include <vector>
#include <memory>
#include <functional>

/**
 * @class MixerWindow
 * @brief Mixing console window with channel strips and master output
 *
 * MixerWindow provides a traditional mixing console interface with:
 *
 * **Per-Track Channel Strips:**
 * - Volume fader with dB scale (-60 to +6 dB)
 * - Pan rotary knob (left/right balance)
 * - 3-band EQ knobs (low, mid, high)
 * - Mute and Solo buttons
 * - VU meter showing peak level
 *
 * **Master Section:**
 * - Master VU meter showing combined output level
 *
 * The window uses Direct2D for smooth, hardware-accelerated rendering
 * with real-time VU meter updates during playback.
 *
 * @note This window hides instead of closing when the close button
 *       is clicked, preserving mixer settings.
 *
 * @see D2DWindow, Track, MainWindow
 */
class MixerWindow : public D2DWindow {
public:
    /**
     * @brief Constructs the mixer window
     */
    MixerWindow();

    /**
     * @brief Destructor - releases geometry resources
     */
    ~MixerWindow() override;

    /**
     * @brief Sets the tracks to display in the mixer
     *
     * The mixer will create a channel strip for each track.
     *
     * @param tracks Pointer to the track vector (owned externally)
     */
    void setTracks(std::vector<std::shared_ptr<Track>>* tracks);

    /** @name Callbacks */
    ///@{

    /// @brief Callback type for mixer value changes
    using ChangeCallback = std::function<void()>;

    /**
     * @brief Sets the callback for mixer value changes
     *
     * Called when any mixer control is adjusted (volume, pan, EQ, mute, solo).
     *
     * @param callback Callback function
     */
    void setChangeCallback(ChangeCallback callback) { m_changeCallback = callback; }

    /// @brief Function type for getting master peak level
    using MasterPeakGetter = std::function<float()>;

    /**
     * @brief Sets the function to get master peak level for VU meter
     * @param getter Function returning master peak level (0.0 to 1.0)
     */
    void setMasterPeakGetter(MasterPeakGetter getter) { m_masterPeakGetter = getter; }
    ///@}

    /** @name dB Conversion Utilities */
    ///@{

    /**
     * @brief Converts linear amplitude to decibels
     * @param linear Linear amplitude value
     * @return Value in decibels
     */
    static float linearToDB(float linear);

    /**
     * @brief Converts decibels to linear amplitude
     * @param db Value in decibels
     * @return Linear amplitude value
     */
    static float dbToLinear(float db);
    ///@}

    /** @name dB Scale Constants */
    ///@{
    static constexpr float MIN_DB = -60.0f;  ///< Minimum dB value (silence)
    static constexpr float MAX_DB = 6.0f;    ///< Maximum dB value (headroom)
    ///@}

protected:
    /** @name D2DWindow Overrides */
    ///@{
    void onRender(ID2D1RenderTarget* rt) override;
    void onResize(int width, int height) override;
    void onMouseDown(int x, int y, int button) override;
    void onMouseUp(int x, int y, int button) override;
    void onMouseMove(int x, int y) override;

    /**
     * @brief Handles window close by hiding instead of destroying
     * @return Always returns true to prevent destruction
     */
    bool onClose() override { return true; }
    ///@}

private:
    /**
     * @enum ControlType
     * @brief Types of mixer UI controls
     */
    enum class ControlType {
        None,           ///< No control
        VolumeSlider,   ///< Volume fader
        PanKnob,        ///< Pan rotary knob
        LowEQKnob,      ///< Low frequency EQ knob
        MidEQKnob,      ///< Mid frequency EQ knob
        HighEQKnob,     ///< High frequency EQ knob
        MuteButton,     ///< Mute toggle button
        SoloButton      ///< Solo toggle button
    };

    /**
     * @struct Control
     * @brief Represents a mixer UI control
     */
    struct Control {
        ControlType type;       ///< Type of control
        int trackIndex;         ///< Index of the associated track
        float x, y, w, h;       ///< Control bounds in DIPs
        bool hovered = false;   ///< Mouse is over control
    };

    /** @name Drawing Methods */
    ///@{

    /**
     * @brief Draws the master VU meter
     * @param rt Render target
     * @param x Left edge position
     * @param y Top edge position
     * @param width VU meter width
     * @param height VU meter height
     */
    void drawMasterVUMeter(ID2D1RenderTarget* rt, float x, float y, float width, float height);

    /**
     * @brief Draws a complete channel strip for one track
     * @param rt Render target
     * @param trackIndex Index of the track
     * @param x Left edge position
     * @param y Top edge position
     * @param width Channel strip width
     * @param height Channel strip height
     */
    void drawChannelStrip(ID2D1RenderTarget* rt, int trackIndex, float x, float y, float width, float height);

    /**
     * @brief Draws a VU meter
     * @param rt Render target
     * @param x Left edge position
     * @param y Top edge position
     * @param width Meter width
     * @param height Meter height
     * @param peakLevel Peak level (0.0 to 1.0)
     */
    void drawVUMeter(ID2D1RenderTarget* rt, float x, float y, float width, float height, float peakLevel);

    /**
     * @brief Draws a volume slider/fader
     */
    void drawVolumeSlider(ID2D1RenderTarget* rt, float x, float y, float width, float height, float volumeDB, bool hovered);

    /**
     * @brief Draws a rotary knob control
     */
    void drawRotaryKnob(ID2D1RenderTarget* rt, float x, float y, float radius, float value, bool hovered, const wchar_t* label);

    /**
     * @brief Draws a button (mute/solo)
     */
    void drawButton(ID2D1RenderTarget* rt, float x, float y, float width, float height, const wchar_t* text, bool active, bool hovered);
    ///@}

    /** @name Hit Testing and Value Conversion */
    ///@{
    Control* getControlAtPosition(int x, int y);
    float getValueFromSliderY(int y, float sliderY, float sliderHeight);
    float getValueFromKnobAngle(int mouseX, int mouseY, float knobCenterX, float knobCenterY);
    static float getDBFromSliderY(int y, float sliderY, float sliderHeight);
    ///@}

    /** @name Layout Constants */
    ///@{
    static constexpr float MASTER_VU_WIDTH = 60.0f;   ///< Width of master VU section
    static constexpr float CHANNEL_WIDTH = 150.0f;    ///< Width of each channel strip
    static constexpr float CHANNEL_SPACING = 20.0f;   ///< Spacing between channels
    static constexpr float MARGIN = 20.0f;            ///< Window margin
    static constexpr float KNOB_RADIUS = 20.0f;       ///< Rotary knob radius
    static constexpr float SLIDER_HEIGHT = 150.0f;    ///< Volume slider height
    static constexpr float SLIDER_WIDTH = 30.0f;      ///< Volume slider width
    static constexpr float VU_METER_WIDTH = 22.0f;    ///< VU meter width
    static constexpr float BUTTON_HEIGHT = 30.0f;     ///< Button height
    ///@}

    // Data
    std::vector<std::shared_ptr<Track>>* m_tracks = nullptr;  ///< Tracks to display
    std::vector<Control> m_controls;              ///< All mixer controls
    Control* m_draggedControl = nullptr;          ///< Control being dragged
    ChangeCallback m_changeCallback;              ///< Value change callback
    MasterPeakGetter m_masterPeakGetter;          ///< Master peak level getter

    // Cached rendering resources
    ID2D1PathGeometry* m_knobTickGeometry = nullptr;  ///< Cached knob tick marks
};
