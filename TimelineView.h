/**
 * @file TimelineView.h
 * @brief Timeline/sequencer view for audio track editing
 *
 * This file contains the TimelineView class which provides the main
 * timeline interface for viewing and editing audio tracks. It displays
 * a time ruler, track headers, audio regions with waveforms, and supports
 * interactive editing operations.
 */

#pragma once
#include "D2DWindow.h"
#include "Track.h"
#include <vector>
#include <memory>
#include <functional>

/**
 * @class TimelineView
 * @brief Main timeline/sequencer view for audio track editing
 *
 * TimelineView is the primary editing interface for WavPlayer, displaying:
 * - Time ruler with beat/time grid
 * - Track headers with name, mute/solo/arm buttons
 * - Audio regions with waveform visualization
 * - Playhead indicator
 * - Horizontal scrollbar
 *
 * The view supports various interactions:
 * - Clicking ruler or track area to set playhead position
 * - Dragging regions to move them on the timeline
 * - Clicking track header buttons for mute/solo/arm
 * - Double-clicking track names to edit them
 * - Mouse wheel zooming (with Ctrl) and scrolling
 * - Right-click context menus for regions and tracks
 *
 * The timeline uses device-independent pixels (DIPs) for coordinates
 * and supports automatic scrolling to follow the playhead during playback.
 *
 * @note Inherits from D2DWindow for Direct2D rendering support.
 *
 * @see D2DWindow, Track, TrackRegion, MainWindow
 */
class TimelineView : public D2DWindow {
public:
    /// @brief Callback type for playhead position changes
    using PlayheadCallback = std::function<void(double)>;

    /// @brief Callback type for region add/remove/change notifications
    using RegionChangedCallback = std::function<void()>;

    /// @brief Callback type for track deletion requests
    using TrackDeleteCallback = std::function<void()>;

    /**
     * @brief Destructor - releases resources
     */
    ~TimelineView();

    /** @name Track Management */
    ///@{

    /**
     * @brief Adds a track to the timeline
     * @param track Shared pointer to the track to add
     */
    void addTrack(std::shared_ptr<Track> track);

    /**
     * @brief Removes a track from the timeline
     * @param index Index of the track to remove
     */
    void removeTrack(size_t index);

    /**
     * @brief Gets read-only access to the tracks
     * @return Const reference to the track vector
     */
    const std::vector<std::shared_ptr<Track>>& getTracks() const { return m_tracks; }

    /**
     * @brief Checks if any track is armed for recording
     * @return true if at least one track has record arm enabled
     */
    bool hasArmedTrack() const;

    /**
     * @brief Gets the first armed track for recording
     * @return Shared pointer to the first armed track, or nullptr if none
     */
    std::shared_ptr<Track> getFirstArmedTrack() const;
    ///@}

    /** @name Playhead Control */
    ///@{

    /**
     * @brief Sets the playhead position
     * @param seconds Position in seconds
     * @param notifyCallback If true, triggers the playhead changed callback
     */
    void setPlayheadPosition(double seconds, bool notifyCallback = true);

    /**
     * @brief Gets the current playhead position
     * @return Position in seconds
     */
    double getPlayheadPosition() const { return m_playheadPosition; }

    /**
     * @brief Sets the callback for playhead position changes
     * @param cb Callback function receiving the new position in seconds
     */
    void setPlayheadCallback(PlayheadCallback cb) { m_onPlayheadChanged = cb; }
    ///@}

    /** @name Callbacks */
    ///@{

    /**
     * @brief Sets the callback for region changes
     *
     * Called when regions are added, removed, or modified.
     *
     * @param cb Callback function
     */
    void setRegionChangedCallback(RegionChangedCallback cb) { m_onRegionChanged = std::move(cb); }

    /**
     * @brief Sets the callback for track deletion requests
     * @param cb Callback function
     */
    void setTrackDeleteCallback(TrackDeleteCallback cb) { m_onTrackDelete = std::move(cb); }
    ///@}

    /** @name Timeline Settings */
    ///@{

    /**
     * @brief Sets the total timeline duration
     * @param duration Duration in seconds
     */
    void setTimelineDuration(double duration);

    /**
     * @brief Enables or disables auto-scroll to follow playhead
     * @param follow true to auto-scroll during playback
     */
    void setFollowPlayhead(bool follow) { m_followPlayhead = follow; }

    /**
     * @brief Checks if follow playhead is enabled
     * @return true if auto-scrolling is enabled
     */
    bool getFollowPlayhead() const { return m_followPlayhead; }
    ///@}

    /** @name View Settings */
    ///@{

    /**
     * @brief Sets the horizontal zoom level
     * @param pps Pixels per second (higher = more zoomed in)
     */
    void setPixelsPerSecond(double pps);

    /**
     * @brief Gets the horizontal zoom level
     * @return Pixels per second
     */
    double getPixelsPerSecond() const { return m_pixelsPerSecond; }

    /**
     * @brief Sets the horizontal scroll position
     * @param x Scroll offset in pixels
     */
    void setScrollX(double x);

    /**
     * @brief Gets the horizontal scroll position
     * @return Scroll offset in pixels
     */
    double getScrollX() const { return m_scrollX; }

    /**
     * @brief Sets the vertical scroll position
     * @param y Scroll offset in pixels
     */
    void setScrollY(int y);

    /**
     * @brief Gets the vertical scroll position
     * @return Scroll offset in pixels
     */
    int getScrollY() const { return m_scrollY; }
    ///@}

    /** @name Grid Settings */
    ///@{

    /**
     * @brief Sets the tempo for grid lines
     * @param bpm Beats per minute
     */
    void setBPM(double bpm) { if (m_bpm != bpm) { m_bpm = bpm; invalidate(); } }

    /**
     * @brief Enables or disables snap-to-grid
     * @param snap true to snap region positions to grid
     */
    void setSnapToGrid(bool snap) { m_snapToGrid = snap; }

    /**
     * @brief Enables or disables grid display
     * @param show true to show grid lines
     */
    void setShowGrid(bool show) { if (m_showGrid != show) { m_showGrid = show; invalidate(); } }

    /**
     * @brief Checks if grid is visible
     * @return true if grid lines are displayed
     */
    bool getShowGrid() const { return m_showGrid; }

    /**
     * @brief Checks if snap-to-grid is enabled
     * @return true if snapping is enabled
     */
    bool getSnapToGrid() const { return m_snapToGrid; }
    ///@}

    /** @name Selection */
    ///@{

    /**
     * @brief Gets the selected track index
     * @return Index of the selected track, or -1 if none
     */
    int getSelectedTrackIndex() const { return m_selectedTrack; }

    /**
     * @brief Sets the selected track
     * @param index Index of the track to select (-1 to deselect)
     */
    void setSelectedTrackIndex(int index);

    /**
     * @brief Gets the selected region index within the selected track
     * @return Index of the selected region, or -1 if none
     */
    int getSelectedRegionIndex() const { return m_selectedRegion; }

    /**
     * @brief Sets the selected region
     * @param trackIndex Index of the track containing the region
     * @param regionIndex Index of the region within the track
     */
    void setSelectedRegion(int trackIndex, int regionIndex);

    /**
     * @brief Clears the region selection
     */
    void clearRegionSelection();
    ///@}

    /** @name Layout Constants */
    ///@{
    static constexpr int TRACK_HEADER_WIDTH = 200;  ///< Width of track header panel in pixels
    static constexpr int RULER_HEIGHT = 30;         ///< Height of the time ruler in pixels
    ///@}

protected:
    /** @name D2DWindow Overrides */
    ///@{
    void onRender(ID2D1RenderTarget* rt) override;
    void onResize(int width, int height) override;
    void onMouseDown(int x, int y, int button) override;
    void onMouseUp(int x, int y, int button) override;
    void onMouseMove(int x, int y) override;
    void onMouseWheel(int x, int y, int delta) override;
    void onDoubleClick(int x, int y, int button) override;
    void onHScroll(HWND scrollBar, int request, int pos) override;
    ///@}

private:
    /** @name Rendering Methods */
    ///@{
    void drawRuler(ID2D1RenderTarget* rt);          ///< Draws the time ruler
    void drawGrid(ID2D1RenderTarget* rt);           ///< Draws beat/time grid lines
    void drawTracks(ID2D1RenderTarget* rt);         ///< Draws all tracks
    void drawTrackHeader(ID2D1RenderTarget* rt, Track& track, float y, float height, bool isSelected);
    void drawTrackContent(ID2D1RenderTarget* rt, Track& track, float y, float height, size_t trackIndex);
    void drawWaveform(ID2D1RenderTarget* rt, const TrackRegion& region,
        float trackY, float trackHeight, const Color& color, bool isSelected);
    void drawPlayhead(ID2D1RenderTarget* rt);       ///< Draws the playhead indicator
    void drawScrollbar(ID2D1RenderTarget* rt);      ///< Draws the horizontal scrollbar
    ///@}

    /** @name Geometry Management */
    ///@{
    void initializeGeometries();                     ///< Creates cached geometries
    void releaseGeometries();                        ///< Releases cached geometries
    ///@}

    /** @name Coordinate Conversion */
    ///@{
    double pixelToTime(int x) const;                 ///< Converts pixel X to time
    int timeToPixel(double time) const;              ///< Converts time to pixel X
    double snapTime(double time) const;              ///< Snaps time to grid if enabled
    int getTrackAtY(int y) const;                    ///< Gets track index at Y position
    void ensurePlayheadVisible();                    ///< Scrolls to show playhead
    int getVisualHeight() const;                     ///< Gets total visual height
    ///@}

    /**
     * @struct ScrollbarMetrics
     * @brief Metrics for horizontal scrollbar rendering
     */
    struct ScrollbarMetrics {
        float barX = 0.0f;          ///< Scrollbar track left edge
        float barY = 0.0f;          ///< Scrollbar track top edge
        float barWidth = 0.0f;      ///< Scrollbar track width
        float barHeight = 0.0f;     ///< Scrollbar track height
        float thumbX = 0.0f;        ///< Scrollbar thumb left edge
        float thumbWidth = 0.0f;    ///< Scrollbar thumb width
    };

    /**
     * @brief Computes scrollbar dimensions
     * @param metrics Output structure for scrollbar metrics
     * @return true if scrollbar should be visible
     */
    bool computeScrollbarMetrics(ScrollbarMetrics& metrics) const;

    /** @name Track Header Interaction */
    ///@{

    /**
     * @enum TrackButton
     * @brief Track header button types
     */
    enum class TrackButton { None, Mute, Solo, Arm };

    TrackButton getButtonAtPosition(int trackIndex, int x, int y) const;
    int getTrackYPosition(int trackIndex) const;
    int hitTestRegion(int trackIndex, int x, int y) const;
    ///@}

    /** @name Context Menus */
    ///@{
    void showRegionContextMenu(int x, int y);
    bool deleteSelectedRegion();
    void showTrackContextMenu(int x, int y);
    bool deleteSelectedTrack();
    ///@}

    /** @name Scroll Management */
    ///@{
    void updateScrollMetrics();
    double getMaxScrollX() const;
    ///@}

    /** @name Track Name Editing */
    ///@{
    void startTrackNameEdit(int trackIndex);         ///< Begins inline name editing
    void commitTrackNameEdit();                      ///< Saves edited track name
    void cancelTrackNameEdit();                      ///< Cancels name editing
    bool isEditingTrackName() const { return m_editingTrackIndex >= 0; }
    static LRESULT CALLBACK EditSubclassProc(HWND hwnd, UINT msg, WPARAM wParam,
        LPARAM lParam, UINT_PTR uIdSubclass,
        DWORD_PTR dwRefData);
    ///@}

    // Track data
    std::vector<std::shared_ptr<Track>> m_tracks;   ///< Tracks in the timeline

    // Timeline state
    double m_playheadPosition = 0.0;    ///< Current playhead position (seconds)
    double m_pixelsPerSecond = 100.0;   ///< Horizontal zoom level
    double m_scrollX = 0.0;             ///< Horizontal scroll offset (pixels)
    int m_scrollY = 0;                  ///< Vertical scroll offset (pixels)
    double m_timelineDuration = 0.0;    ///< Total timeline duration (seconds)

    // Grid settings
    double m_bpm = 120.0;               ///< Tempo for grid lines
    bool m_snapToGrid = true;           ///< Snap-to-grid enabled
    bool m_showGrid = true;             ///< Grid visibility
    bool m_followPlayhead = true;       ///< Auto-scroll to follow playhead

    // Interaction state
    bool m_draggingPlayhead = false;    ///< Currently dragging playhead
    bool m_draggingRegion = false;      ///< Currently dragging a region
    bool m_draggingScrollbar = false;   ///< Currently dragging scrollbar thumb
    int m_selectedTrack = -1;           ///< Selected track index (-1 = none)
    int m_selectedRegion = -1;          ///< Selected region index (-1 = none)
    int m_dragStartX = 0;               ///< Mouse X at drag start
    int m_dragStartY = 0;               ///< Mouse Y at drag start
    double m_dragStartTime = 0.0;       ///< Region time at drag start
    float m_scrollbarDragOffset = 0.0f; ///< Offset within scrollbar thumb

    // Track name editing
    HWND m_editControl = nullptr;       ///< Edit control for track name
    HFONT m_editFont = nullptr;         ///< Font for edit control
    int m_editingTrackIndex = -1;       ///< Track being edited (-1 = none)

    // Callbacks
    PlayheadCallback m_onPlayheadChanged;       ///< Playhead change callback
    RegionChangedCallback m_onRegionChanged;    ///< Region change callback
    TrackDeleteCallback m_onTrackDelete;        ///< Track delete callback

    // Scrollbar state
    bool m_scrollbarVisible = false;    ///< Scrollbar visibility
    float m_scrollbarHeightDip = 0.0f;  ///< Scrollbar height in DIPs

    // Cached geometries for performance
    ID2D1PathGeometry* m_playheadGeometry = nullptr;  ///< Cached playhead shape
};
