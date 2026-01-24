/**
 * @file TransportBar.h
 * @brief Transport controls bar for audio playback
 *
 * This file contains the TransportBar class which provides the main
 * playback control interface including play, pause, stop, record,
 * rewind, and fast forward buttons, as well as time display.
 */

#pragma once
#include "D2DWindow.h"
#include "TooltipWindow.h"
#include <functional>

/**
 * @class TransportBar
 * @brief Transport control bar with playback buttons and time display
 *
 * TransportBar provides the standard DAW transport controls:
 * - Play/Pause button (toggles playback)
 * - Stop button (stops playback)
 * - Rewind button (moves playhead backward)
 * - Fast Forward button (moves playhead forward)
 * - Record button (starts/stops recording)
 * - Follow Playhead toggle (auto-scroll during playback)
 *
 * The bar also displays:
 * - Current playhead position (MM:SS.mmm format)
 * - Total duration
 * - Current BPM (beats per minute)
 *
 * Buttons have hover states, press states, and tooltips.
 * The bar uses Direct2D for hardware-accelerated rendering.
 *
 * @note Inherits from D2DWindow for Direct2D rendering support.
 *
 * @see D2DWindow, MainWindow, TooltipWindow
 */
class TransportBar : public D2DWindow {
public:
    /// @brief Generic callback type for button actions
    using Callback = std::function<void()>;

    /// @brief Callback type for position change events
    using PositionCallback = std::function<void(double)>;

    /**
     * @brief Destructor - releases geometry resources
     */
    ~TransportBar() { releaseGeometries(); }

    /** @name Callback Setters
     *  Methods for setting button action callbacks
     */
    ///@{

    /**
     * @brief Sets the callback for the Follow Playhead toggle
     * @param cb Callback function
     */
    void setFollowPlayheadCallback(Callback cb) { m_onFollowPlayhead = cb; }

    /**
     * @brief Sets the callback for the Play button
     * @param cb Callback function
     */
    void setPlayCallback(Callback cb) { m_onPlay = cb; }

    /**
     * @brief Sets the callback for the Stop button
     * @param cb Callback function
     */
    void setStopCallback(Callback cb) { m_onStop = cb; }

    /**
     * @brief Sets the callback for the Pause button
     * @param cb Callback function
     */
    void setPauseCallback(Callback cb) { m_onPause = cb; }

    /**
     * @brief Sets the callback for the Rewind button
     * @param cb Callback function
     */
    void setRewindCallback(Callback cb) { m_onRewind = cb; }

    /**
     * @brief Sets the callback for the Fast Forward button
     * @param cb Callback function
     */
    void setFastForwardCallback(Callback cb) { m_onFastForward = cb; }

    /**
     * @brief Sets the callback for the Record button
     * @param cb Callback function
     */
    void setRecordCallback(Callback cb) { m_onRecord = cb; }
    ///@}

    /** @name State Setters
     *  Methods for updating transport state display
     */
    ///@{

    /**
     * @brief Sets the playing state
     * @param playing true if currently playing
     */
    void setPlaying(bool playing) { if (m_isPlaying != playing) { m_isPlaying = playing; invalidate(); } }

    /**
     * @brief Sets the recording state
     * @param recording true if currently recording
     */
    void setRecording(bool recording) { if (m_isRecording != recording) { m_isRecording = recording; invalidate(); } }

    /**
     * @brief Sets the follow playhead state
     * @param following true if auto-scroll is enabled
     */
    void setFollowingPlayhead(bool following) { if (m_isFollowingPlayhead != following) { m_isFollowingPlayhead = following; invalidate(); } }

    /**
     * @brief Checks if currently recording
     * @return true if recording is active
     */
    bool isRecording() const { return m_isRecording; }

    /**
     * @brief Sets the current playhead position for display
     * @param seconds Position in seconds
     */
    void setPosition(double seconds);

    /**
     * @brief Sets the total duration for display
     * @param seconds Duration in seconds
     */
    void setDuration(double seconds);

    /**
     * @brief Sets the BPM for display
     * @param bpm Beats per minute
     */
    void setBPM(double bpm) { if (m_bpm != bpm) { m_bpm = bpm; invalidate(); } }

    /**
     * @brief Sets whether audio is loaded in the project
     *
     * This affects the enabled state of certain buttons.
     *
     * @param loaded true if audio content is loaded
     */
    void setHasAudioLoaded(bool loaded) { m_hasAudioLoaded = loaded; }
    ///@}

protected:
    /** @name D2DWindow Overrides */
    ///@{
    void onRender(ID2D1RenderTarget* rt) override;
    void onResize(int width, int height) override;
    void onMouseDown(int x, int y, int button) override;
    void onMouseUp(int x, int y, int button) override;
    void onMouseMove(int x, int y) override;
    void onMouseLeave() override;
    void onTimer(UINT_PTR timerId) override;
    ///@}

private:
    /**
     * @struct Button
     * @brief Represents a transport bar button
     */
    struct Button {
        float x, y, w, h;               ///< Button bounds in DIPs
        /**
         * @enum Type
         * @brief Transport button types
         */
        enum Type { FollowPlayhead, Play, Stop, Pause, Rewind, FastForward, Record } type;
        bool hovered = false;           ///< Mouse is over button
        bool pressed = false;           ///< Button is being pressed
        std::wstring tooltip;           ///< Tooltip text
    };

    /** @name Layout and Drawing */
    ///@{
    void layoutButtons();               ///< Calculates button positions
    void drawButton(ID2D1RenderTarget* rt, const Button& btn);
    void drawFollowPlayheadIcon(ID2D1RenderTarget* rt, float cx, float cy, float size);
    void drawPlayIcon(ID2D1RenderTarget* rt, float cx, float cy, float size);
    void drawPauseIcon(ID2D1RenderTarget* rt, float cx, float cy, float size);
    void drawStopIcon(ID2D1RenderTarget* rt, float cx, float cy, float size);
    void drawRewindIcon(ID2D1RenderTarget* rt, float cx, float cy, float size);
    void drawFastForwardIcon(ID2D1RenderTarget* rt, float cx, float cy, float size);
    void drawRecordIcon(ID2D1RenderTarget* rt, float cx, float cy, float size);
    ///@}

    /** @name Resource Management */
    ///@{
    void initializeGeometries();        ///< Creates cached path geometries
    void releaseGeometries();           ///< Releases cached geometries
    ///@}

    /** @name Utility Methods */
    ///@{
    std::wstring formatTime(double seconds);  ///< Formats time as MM:SS.mmm
    std::wstring getTooltipForButton(Button::Type type) const;
    void updateTooltip();               ///< Updates tooltip position and visibility
    ///@}

    // Button data
    std::vector<Button> m_buttons;      ///< Transport buttons
    bool m_buttonsInitialized = false;  ///< Buttons have been laid out

    // Cached geometries for performance
    ID2D1PathGeometry* m_playGeometry = nullptr;        ///< Play icon triangle
    ID2D1PathGeometry* m_rewindGeometry = nullptr;      ///< Rewind icon triangles
    ID2D1PathGeometry* m_fastForwardGeometry = nullptr; ///< Fast forward icon triangles

    // Cached strings for performance
    std::wstring m_cachedPositionStr;   ///< Cached position display string
    std::wstring m_cachedDurationStr;   ///< Cached duration display string
    std::wstring m_cachedBpmStr;        ///< Cached BPM display string
    double m_cachedPosition = -1.0;     ///< Last position value
    double m_cachedDuration = -1.0;     ///< Last duration value
    double m_cachedBpm = -1.0;          ///< Last BPM value
    int m_lastWidth = 0;                ///< Last width for layout caching
    int m_lastHeight = 0;               ///< Last height for layout caching

    // Transport state
    bool m_isPlaying = false;           ///< Currently playing
    bool m_isRecording = false;         ///< Currently recording
    bool m_isFollowingPlayhead = true;  ///< Follow playhead enabled
    double m_position = 0.0;            ///< Current position in seconds
    double m_duration = 0.0;            ///< Total duration in seconds
    double m_bpm = 120.0;               ///< Beats per minute

    // Callbacks
    Callback m_onFollowPlayhead;        ///< Follow playhead toggle callback
    Callback m_onPlay;                  ///< Play button callback
    Callback m_onStop;                  ///< Stop button callback
    Callback m_onPause;                 ///< Pause button callback
    Callback m_onRewind;                ///< Rewind button callback
    Callback m_onFastForward;           ///< Fast forward button callback
    Callback m_onRecord;                ///< Record button callback

    bool m_hasAudioLoaded = false;      ///< Audio content is loaded

    // Tooltip state
    TooltipWindow m_tooltip;            ///< Tooltip window for buttons
    static const UINT_PTR TOOLTIP_TIMER_ID = 1001;  ///< Timer ID for tooltip delay
    int m_tooltipButtonIndex = -1;      ///< Button showing tooltip (-1 = none)
    bool m_showTooltip = false;         ///< Tooltip is visible
    int m_lastMouseX = 0;               ///< Last mouse X position
    int m_lastMouseY = 0;               ///< Last mouse Y position
};
