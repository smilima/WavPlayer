/**
 * @file Project.h
 * @brief Project file management for WavPlayer
 *
 * This file contains the Project class which manages the complete state
 * of a WavPlayer project, including tracks, audio clips, and project settings.
 * Projects are saved in the .austd format.
 */

#pragma once
#include "Track.h"
#include "AudioEngine.h"
#include <string>
#include <vector>
#include <memory>
#include <map>

/**
 * @class Project
 * @brief Manages a complete WavPlayer project
 *
 * The Project class is responsible for:
 * - Managing the collection of audio tracks
 * - Caching loaded audio clips to avoid duplicate loading
 * - Saving and loading project files in .austd format
 * - Tracking project modification state
 * - Storing project-wide settings (BPM, sample rate)
 *
 * @note Audio clips are cached by file path to avoid loading the same
 *       file multiple times when used in different track regions.
 *
 * @see Track, AudioClip
 */
class Project {
public:
    /**
     * @brief Constructs a new empty project
     */
    Project();

    /**
     * @brief Default destructor
     */
    ~Project() = default;

    /** @name File Operations
     *  Methods for saving and loading project files
     */
    ///@{

    /**
     * @brief Saves the project to a file
     * @param filename Full path to save the project
     * @return true if saved successfully
     */
    bool save(const std::wstring& filename);

    /**
     * @brief Loads a project from a file
     * @param filename Full path to the project file
     * @return true if loaded successfully
     */
    bool load(const std::wstring& filename);

    /**
     * @brief Clears all project data
     *
     * Removes all tracks, clears the clip cache, and resets
     * to default settings.
     */
    void clear();
    ///@}

    /** @name Project Properties */
    ///@{

    /**
     * @brief Gets the current project filename
     * @return Full path to the project file, or empty if unsaved
     */
    const std::wstring& getFilename() const { return m_filename; }

    /**
     * @brief Sets the project filename
     * @param filename New filename for the project
     */
    void setFilename(const std::wstring& filename) { m_filename = filename; }

    /**
     * @brief Checks if the project has been saved
     * @return true if the project has a filename
     */
    bool hasFilename() const { return !m_filename.empty(); }

    /**
     * @brief Checks if the project has unsaved changes
     * @return true if modified since last save
     */
    bool isModified() const { return m_modified; }

    /**
     * @brief Sets the modification state
     * @param modified true if the project has unsaved changes
     */
    void setModified(bool modified = true) { m_modified = modified; }
    ///@}

    /** @name Project Settings */
    ///@{

    /**
     * @brief Gets the project tempo
     * @return Beats per minute
     */
    double getBPM() const { return m_bpm; }

    /**
     * @brief Sets the project tempo
     * @param bpm Beats per minute
     */
    void setBPM(double bpm) { m_bpm = bpm; m_modified = true; }

    /**
     * @brief Gets the project sample rate
     * @return Sample rate in Hz
     */
    double getSampleRate() const { return m_sampleRate; }

    /**
     * @brief Sets the project sample rate
     * @param rate Sample rate in Hz
     */
    void setSampleRate(double rate) { m_sampleRate = rate; }
    ///@}

    /** @name Track Management */
    ///@{

    /**
     * @brief Adds a track to the project
     * @param track Shared pointer to the track to add
     */
    void addTrack(std::shared_ptr<Track> track);

    /**
     * @brief Removes a track from the project
     * @param index Index of the track to remove
     */
    void removeTrack(size_t index);

    /**
     * @brief Gets mutable access to the tracks
     * @return Reference to the track vector
     */
    std::vector<std::shared_ptr<Track>>& getTracks() { return m_tracks; }

    /**
     * @brief Gets read-only access to the tracks
     * @return Const reference to the track vector
     */
    const std::vector<std::shared_ptr<Track>>& getTracks() const { return m_tracks; }
    ///@}

    /** @name Audio Clip Cache
     *  Methods for managing loaded audio clips
     */
    ///@{

    /**
     * @brief Gets or loads an audio clip from file
     *
     * If the clip is already cached, returns the cached version.
     * Otherwise, loads from disk and adds to the cache.
     *
     * @param filepath Full path to the audio file
     * @return Shared pointer to the AudioClip, or nullptr on failure
     */
    std::shared_ptr<AudioClip> getOrLoadClip(const std::wstring& filepath);

    /**
     * @brief Removes a clip from the cache
     * @param filepath Path of the clip to remove
     */
    void removeClipFromCache(const std::wstring& filepath);

    /**
     * @brief Gets read-only access to the clip cache
     * @return Const reference to the clip cache map
     */
    const std::map<std::wstring, std::shared_ptr<AudioClip>>& getClipCache() const { return m_clipCache; }
    ///@}

    /**
     * @brief Gets the project name for display
     * @return Filename without path/extension, or "Untitled" if unsaved
     */
    std::wstring getProjectName() const;

    /**
     * @brief Checks if any track has audio loaded
     * @return true if at least one region contains a valid clip
     */
    bool hasAudioLoaded() const {
        for (const auto& track : m_tracks) {
            for (const auto& region : track->getRegions()) {
                if (region.clip) {
                    return true;
                }
            }
        }
        return false;
    }

    /// @brief Default file extension for project files
    static constexpr const wchar_t* FILE_EXTENSION = L".austd";

    /// @brief File filter string for file dialogs
    static constexpr const wchar_t* FILE_FILTER = L"Audio Studio Project (*.austd)\0*.austd\0All Files (*.*)\0*.*\0";

private:
    /**
     * @brief Parses project file content
     * @param content File content as a string
     * @return true if parsed successfully
     */
    bool parseProjectFile(const std::wstring& content);

    /**
     * @brief Serializes project to string format
     * @return Project data as a string
     */
    std::wstring serializeProject() const;

    /**
     * @brief Trims whitespace from a string
     * @param str Input string
     * @return Trimmed string
     */
    static std::wstring trim(const std::wstring& str);

    /**
     * @brief Splits a string by delimiter
     * @param str Input string
     * @param delimiter Character to split on
     * @return Vector of substrings
     */
    static std::vector<std::wstring> split(const std::wstring& str, wchar_t delimiter);

    std::wstring m_filename;                ///< Project file path
    bool m_modified = false;                ///< Modification flag

    // Project settings
    double m_bpm = 120.0;                   ///< Tempo in beats per minute
    double m_sampleRate = 44100.0;          ///< Sample rate in Hz

    // Tracks
    std::vector<std::shared_ptr<Track>> m_tracks;  ///< Project tracks

    // Clip cache
    std::map<std::wstring, std::shared_ptr<AudioClip>> m_clipCache;  ///< Loaded clips by path

    /// Reverse mapping for clip-to-path lookup during serialization
    mutable std::map<AudioClip*, std::wstring> m_clipToPathCache;

    /// @brief File format version number
    static constexpr int FILE_VERSION = 1;
};
