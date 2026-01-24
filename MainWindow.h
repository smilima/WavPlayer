/**
 * @file MainWindow.h
 * @brief Main application window for WavPlayer
 *
 * This file contains the MainWindow class which serves as the primary
 * user interface container for the WavPlayer application. It manages
 * all child views, the audio engine, project data, and user interactions.
 */

#pragma once
#include "D2DWindow.h"
#include "TransportBar.h"
#include "TimelineView.h"
#include "AudioEngine.h"
#include "Project.h"
#include "SpectrumWindow.h"
#include "MixerWindow.h"
#include "Settings.h"
#include <memory>
#include <filesystem>
#include <string>
#include <vector>

/**
 * @class MainWindow
 * @brief The main application window containing all UI components
 *
 * MainWindow is the central coordinator for the WavPlayer application.
 * It creates and manages:
 * - TimelineView for displaying and editing tracks
 * - TransportBar for playback controls
 * - AudioEngine for audio playback and recording
 * - Project for managing track and clip data
 * - SpectrumWindow for spectrum analysis and EQ
 * - MixerWindow for per-track mixing controls
 *
 * The window handles:
 * - Project file operations (new, open, save, import)
 * - Playback and recording control
 * - Window layout and resizing
 * - Menu commands and keyboard shortcuts
 * - Drag-and-drop file import
 * - Settings persistence
 *
 * @see TimelineView, TransportBar, AudioEngine, Project
 */
class MainWindow {
public:
    /**
     * @brief Constructs a new MainWindow
     */
    MainWindow();

    /**
     * @brief Destroys the MainWindow and releases resources
     */
    ~MainWindow();

    /**
     * @brief Creates and shows the main window
     *
     * Initializes the window, creates all child views, sets up callbacks,
     * and loads user settings including the last opened project.
     *
     * @param title The window title text
     * @param width Initial window width in pixels
     * @param height Initial window height in pixels
     * @return true if creation succeeded, false otherwise
     */
    bool create(const wchar_t* title, int width, int height);

    /**
     * @brief Gets the native window handle
     * @return The HWND of the main window
     */
    HWND getHWND() const { return m_hwnd; }

    /** @name Project Operations
     *  Methods for managing project files
     */
    ///@{

    /**
     * @brief Creates a new empty project
     *
     * Prompts to save the current project if modified, then creates
     * a new project with a single default track.
     */
    void newProject();

    /**
     * @brief Opens an existing project file
     *
     * Shows a file dialog to select a .austd project file and loads it.
     *
     * @return true if a project was opened successfully
     */
    bool openProject();

    /**
     * @brief Saves the current project
     *
     * Saves to the current filename, or calls saveProjectAs() if untitled.
     *
     * @return true if saved successfully
     */
    bool saveProject();

    /**
     * @brief Saves the project with a new filename
     *
     * Shows a file dialog to select a save location.
     *
     * @return true if saved successfully
     */
    bool saveProjectAs();

    /**
     * @brief Closes the current project
     *
     * Prompts to save if modified, then creates a new empty project.
     *
     * @return true if the project was closed (not cancelled)
     */
    bool closeProject();
    ///@}

    /** @name File Operations
     *  Methods for importing audio files
     */
    ///@{

    /**
     * @brief Shows a dialog to import an audio file
     *
     * Allows the user to select a WAV file to import into the project.
     *
     * @return true if a file was imported successfully
     */
    bool importAudioFile();

    /**
     * @brief Loads an audio file into the first track
     *
     * @param filename Full path to the WAV file to load
     * @return true if loaded successfully
     */
    bool loadAudioFile(const std::wstring& filename);
    ///@}

    /** @name Playback Control
     *  Methods for controlling audio playback
     */
    ///@{

    /**
     * @brief Starts or resumes audio playback
     *
     * Playback begins from the current playhead position.
     */
    void play();

    /**
     * @brief Pauses audio playback
     *
     * The playhead position is preserved for resuming.
     */
    void pause();

    /**
     * @brief Stops audio playback
     *
     * @param resetPlayhead If true, resets playhead to start; if false, preserves position
     */
    void stop(bool resetPlayhead = false);

    /**
     * @brief Toggles between play and pause states
     */
    void togglePlayPause();
    ///@}

    /** @name Recording Control
     *  Methods for audio recording
     */
    ///@{

    /**
     * @brief Starts recording to an armed track
     *
     * Recording starts at the current playhead position.
     * A track must be armed (record-enabled) before recording.
     */
    void startRecording();

    /**
     * @brief Stops the current recording
     *
     * The recorded audio is saved and added to the armed track.
     */
    void stopRecording();

    /**
     * @brief Toggles recording on/off
     */
    void toggleRecording();
    ///@}

private:
    /**
     * @brief Window procedure for handling Windows messages
     */
    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    /** @name Event Handlers */
    ///@{
    void onResize(int width, int height);        ///< Handles window resize
    void onCommand(int id);                       ///< Handles menu commands
    void onDropFiles(HDROP hDrop);               ///< Handles drag-and-drop files
    void onClose();                               ///< Handles window close
    ///@}

    /** @name UI Setup */
    ///@{
    void setupMenus() const;                      ///< Creates the menu bar
    void updatePlaybackPosition();                ///< Updates UI during playback
    void updateWindowTitle();                     ///< Updates title bar text
    void syncProjectToUI();                       ///< Syncs project data to UI
    void syncUIToProject();                       ///< Syncs UI changes to project
    ///@}

    /**
     * @brief Prompts to save if the project has unsaved changes
     * @return true if safe to proceed, false if cancelled
     */
    bool promptSaveIfModified();

    /** @name Recording Helpers */
    ///@{
    void onRecordingComplete(std::shared_ptr<AudioClip> clip);
    bool saveRecordedClip(std::shared_ptr<AudioClip> clip);
    bool autoSaveRecordedClip(std::shared_ptr<AudioClip> clip);
    ///@}

    /** @name Initialization */
    ///@{
    bool registerWindowClass() const;             ///< Registers the window class
    bool createNativeWindow(const wchar_t* title, int width, int height);
    bool initializeAudioEngine();                 ///< Initializes audio subsystem
    void createChildViews();                      ///< Creates child UI components
    void configureTimelineCallbacks();            ///< Sets up timeline callbacks
    void configureTransportCallbacks();           ///< Sets up transport callbacks
    void configureAudioCallbacks();               ///< Sets up audio engine callbacks
    ///@}

    /** @name Playback Timer */
    ///@{
    void startPlaybackTimer();                    ///< Starts the UI update timer
    void stopPlaybackTimer();                     ///< Stops the UI update timer
    ///@}

    /** @name Project Management */
    ///@{
    void ensureAudioEngineTracks();              ///< Syncs tracks to audio engine
    double calculateProjectDuration() const;      ///< Calculates total duration
    void applyProjectDuration(double duration);   ///< Sets duration on components
    void refreshProjectDuration();                ///< Recalculates and applies duration
    void resetPlaybackToStart();                  ///< Moves playhead to start
    void skipPlayhead(double deltaSeconds);       ///< Moves playhead by delta
    void addDefaultTrack();                       ///< Adds a default track
    void resetTrackNumbering();                   ///< Resets track name counter
    void markProjectModified();                   ///< Marks project as changed
    ///@}

    /** @name Track Operations */
    ///@{
    void handleTrackAdd();                        ///< Handles adding a new track
    void handleTrackDelete();                     ///< Handles deleting selected track
    bool shouldDeleteTrackAudio(const std::shared_ptr<Track>& track,
        std::vector<std::wstring>& filesToDelete) const;
    void deleteAudioFiles(const std::vector<std::wstring>& filesToDelete);
    ///@}

    /** @name View Settings */
    ///@{
    void toggleFollowPlayhead();                  ///< Toggles auto-scroll mode
    void updateFollowPlayheadMenu();              ///< Updates menu checkmark
    ///@}

    /** @name Settings Persistence */
    ///@{
    void loadSettings();                          ///< Loads user settings
    void saveSettings();                          ///< Saves user settings
    void saveWindowPosition();                    ///< Saves window position/size
    void saveMixerWindowPosition();               ///< Saves mixer window state
    bool tryLoadLastProject();                    ///< Attempts to load last project
    ///@}

    /**
     * @brief Shows the About dialog
     */
    void showAboutDialog() const;

    // Member variables
    HWND m_hwnd = nullptr;                        ///< Native window handle
    UINT_PTR m_timerId = 0;                       ///< Playback update timer ID
    Settings m_settings;                          ///< User settings manager

    std::unique_ptr<TransportBar> m_transportBar; ///< Transport control bar
    std::unique_ptr<TimelineView> m_timelineView; ///< Timeline/sequencer view
    std::unique_ptr<AudioEngine> m_audioEngine;   ///< Audio playback/recording engine
    std::unique_ptr<Project> m_project;           ///< Current project data
    std::unique_ptr<SpectrumWindow> m_spectrumWindow; ///< Spectrum analyzer window
    std::unique_ptr<MixerWindow> m_mixerWindow;   ///< Track mixer window

    int m_nextTrackNumber = 2;                    ///< Counter for track naming
    int m_recordingCount = 0;                     ///< Number of recordings made
    int m_recordingTrackIndex = -1;               ///< Index of track being recorded to
    std::shared_ptr<Track> m_recordingTrack;      ///< Track currently recording
    double m_recordingStartPosition = 0.0;        ///< Position where recording started
};
