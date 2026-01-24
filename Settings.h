/**
 * @file Settings.h
 * @brief Application settings persistence
 *
 * This file contains the Settings class which manages loading and saving
 * of user preferences and window positions using INI file format.
 */

#pragma once
#include <Windows.h>
#include <string>

/**
 * @class Settings
 * @brief Manages application settings persistence
 *
 * Settings provides persistence for user preferences across sessions,
 * including:
 * - Main window position, size, and maximized state
 * - Mixer window position, size, and visibility
 * - Timeline view settings (zoom, grid, follow playhead)
 * - Last opened project path for auto-loading
 *
 * Settings are stored in an INI file in the user's AppData folder
 * (WavPlayer.ini), using standard Windows INI file APIs.
 *
 * @note Settings are automatically loaded when the Settings object
 *       is created but must be explicitly saved via save().
 *
 * @see MainWindow
 */
class Settings {
public:
    /**
     * @brief Constructs Settings and loads from file
     */
    Settings();

    /**
     * @brief Default destructor
     */
    ~Settings() = default;

    /** @name File Operations */
    ///@{

    /**
     * @brief Loads settings from the INI file
     *
     * Reads all settings from the settings file. If the file doesn't
     * exist, default values are used.
     */
    void load();

    /**
     * @brief Saves settings to the INI file
     *
     * Writes all current settings to the settings file.
     */
    void save();
    ///@}

    /** @name Main Window Settings */
    ///@{

    /**
     * @brief Gets the main window X position
     * @return X position in screen pixels
     */
    int getWindowX() const { return m_windowX; }

    /**
     * @brief Gets the main window Y position
     * @return Y position in screen pixels
     */
    int getWindowY() const { return m_windowY; }

    /**
     * @brief Gets the main window width
     * @return Width in pixels
     */
    int getWindowWidth() const { return m_windowWidth; }

    /**
     * @brief Gets the main window height
     * @return Height in pixels
     */
    int getWindowHeight() const { return m_windowHeight; }

    /**
     * @brief Checks if the main window was maximized
     * @return true if window was maximized
     */
    bool getWindowMaximized() const { return m_windowMaximized; }

    /**
     * @brief Sets the main window X position
     * @param x X position in screen pixels
     */
    void setWindowX(int x) { m_windowX = x; }

    /**
     * @brief Sets the main window Y position
     * @param y Y position in screen pixels
     */
    void setWindowY(int y) { m_windowY = y; }

    /**
     * @brief Sets the main window width
     * @param width Width in pixels
     */
    void setWindowWidth(int width) { m_windowWidth = width; }

    /**
     * @brief Sets the main window height
     * @param height Height in pixels
     */
    void setWindowHeight(int height) { m_windowHeight = height; }

    /**
     * @brief Sets the main window maximized state
     * @param maximized true if window is maximized
     */
    void setWindowMaximized(bool maximized) { m_windowMaximized = maximized; }
    ///@}

    /** @name Mixer Window Settings */
    ///@{

    /**
     * @brief Gets the mixer window X position
     * @return X position in screen pixels
     */
    int getMixerWindowX() const { return m_mixerWindowX; }

    /**
     * @brief Gets the mixer window Y position
     * @return Y position in screen pixels
     */
    int getMixerWindowY() const { return m_mixerWindowY; }

    /**
     * @brief Gets the mixer window width
     * @return Width in pixels
     */
    int getMixerWindowWidth() const { return m_mixerWindowWidth; }

    /**
     * @brief Gets the mixer window height
     * @return Height in pixels
     */
    int getMixerWindowHeight() const { return m_mixerWindowHeight; }

    /**
     * @brief Checks if the mixer window was visible
     * @return true if mixer window was visible
     */
    bool getMixerWindowVisible() const { return m_mixerWindowVisible; }

    /**
     * @brief Sets the mixer window X position
     * @param x X position in screen pixels
     */
    void setMixerWindowX(int x) { m_mixerWindowX = x; }

    /**
     * @brief Sets the mixer window Y position
     * @param y Y position in screen pixels
     */
    void setMixerWindowY(int y) { m_mixerWindowY = y; }

    /**
     * @brief Sets the mixer window width
     * @param width Width in pixels
     */
    void setMixerWindowWidth(int width) { m_mixerWindowWidth = width; }

    /**
     * @brief Sets the mixer window height
     * @param height Height in pixels
     */
    void setMixerWindowHeight(int height) { m_mixerWindowHeight = height; }

    /**
     * @brief Sets the mixer window visibility state
     * @param visible true if mixer window is visible
     */
    void setMixerWindowVisible(bool visible) { m_mixerWindowVisible = visible; }
    ///@}

    /** @name Timeline Settings */
    ///@{

    /**
     * @brief Gets the timeline zoom level
     * @return Pixels per second
     */
    double getPixelsPerSecond() const { return m_pixelsPerSecond; }

    /**
     * @brief Checks if follow playhead is enabled
     * @return true if timeline auto-scrolls during playback
     */
    bool getFollowPlayhead() const { return m_followPlayhead; }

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

    /**
     * @brief Gets the default BPM
     * @return Beats per minute
     */
    double getBPM() const { return m_bpm; }

    /**
     * @brief Sets the timeline zoom level
     * @param pps Pixels per second
     */
    void setPixelsPerSecond(double pps) { m_pixelsPerSecond = pps; }

    /**
     * @brief Sets the follow playhead state
     * @param follow true to enable auto-scrolling
     */
    void setFollowPlayhead(bool follow) { m_followPlayhead = follow; }

    /**
     * @brief Sets the grid visibility
     * @param show true to show grid lines
     */
    void setShowGrid(bool show) { m_showGrid = show; }

    /**
     * @brief Sets the snap-to-grid state
     * @param snap true to enable snapping
     */
    void setSnapToGrid(bool snap) { m_snapToGrid = snap; }

    /**
     * @brief Sets the default BPM
     * @param bpm Beats per minute
     */
    void setBPM(double bpm) { m_bpm = bpm; }
    ///@}

    /** @name Project Settings */
    ///@{

    /**
     * @brief Gets the path of the last opened project
     * @return Full path to the last .austd file, or empty if none
     */
    std::wstring getLastProjectPath() const { return m_lastProjectPath; }

    /**
     * @brief Sets the path of the last opened project
     * @param path Full path to the .austd file
     */
    void setLastProjectPath(const std::wstring& path) { m_lastProjectPath = path; }
    ///@}

private:
    /** @name INI File Helpers */
    ///@{
    std::wstring getSettingsFilePath();
    int readInt(const wchar_t* section, const wchar_t* key, int defaultValue);
    double readDouble(const wchar_t* section, const wchar_t* key, double defaultValue);
    bool readBool(const wchar_t* section, const wchar_t* key, bool defaultValue);
    std::wstring readString(const wchar_t* section, const wchar_t* key, const std::wstring& defaultValue);

    void writeInt(const wchar_t* section, const wchar_t* key, int value);
    void writeDouble(const wchar_t* section, const wchar_t* key, double value);
    void writeBool(const wchar_t* section, const wchar_t* key, bool value);
    void writeString(const wchar_t* section, const wchar_t* key, const std::wstring& value);
    ///@}

    std::wstring m_settingsPath;        ///< Full path to settings file

    // Main window settings
    int m_windowX = 100;                ///< Main window X position
    int m_windowY = 100;                ///< Main window Y position
    int m_windowWidth = 1280;           ///< Main window width
    int m_windowHeight = 720;           ///< Main window height
    bool m_windowMaximized = false;     ///< Main window maximized state

    // Mixer window settings
    int m_mixerWindowX = 100;           ///< Mixer window X position
    int m_mixerWindowY = 100;           ///< Mixer window Y position
    int m_mixerWindowWidth = 800;       ///< Mixer window width
    int m_mixerWindowHeight = 600;      ///< Mixer window height
    bool m_mixerWindowVisible = false;  ///< Mixer window visibility

    // Timeline settings
    double m_pixelsPerSecond = 100.0;   ///< Timeline zoom level
    bool m_followPlayhead = true;       ///< Follow playhead enabled
    bool m_showGrid = true;             ///< Grid visibility
    bool m_snapToGrid = true;           ///< Snap-to-grid enabled
    double m_bpm = 120.0;               ///< Default tempo

    // Project settings
    std::wstring m_lastProjectPath;     ///< Last opened project path
};
