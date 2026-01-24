/**
 * @file Track.h
 * @brief Audio track and region definitions for WavPlayer
 *
 * This file contains the Track class representing an audio track in the
 * timeline, and the TrackRegion struct representing a portion of an audio
 * clip placed on a track.
 */

#pragma once
#include "AudioEngine.h"
#include <string>
#include <memory>
#include <algorithm>

/**
 * @struct TrackRegion
 * @brief Represents a portion of an audio clip placed on a track
 *
 * A TrackRegion defines where an audio clip (or portion of it) appears
 * on the timeline. Multiple regions can reference the same AudioClip,
 * and regions can show only a portion of their source clip.
 */
struct TrackRegion {
    std::shared_ptr<AudioClip> clip;    ///< The source audio clip
    double startTime = 0.0;              ///< Position on timeline (seconds)
    double clipOffset = 0.0;             ///< Offset within the clip (seconds)
    double duration = 0.0;               ///< Length of region (seconds)

    /**
     * @brief Gets the end time of the region
     * @return End time in seconds (startTime + duration)
     */
    double endTime() const { return startTime + duration; }
};

/**
 * @class Track
 * @brief Represents an audio track in the timeline
 *
 * A Track contains audio regions and provides mixing controls including:
 * - Volume control
 * - Pan control (left/right balance)
 * - 3-band EQ (low, mid, high)
 * - Mute and Solo states
 * - Record arm for recording
 *
 * Tracks also have visual properties (color, height) and can
 * provide real-time audio data for mixing and VU metering.
 *
 * @see TrackRegion, AudioClip, TimelineView
 */
class Track {
public:
    /**
     * @brief Constructs a new track
     * @param name Track name (default "New Track")
     */
    Track(const std::wstring& name = L"New Track");

    /** @name Basic Properties */
    ///@{

    /**
     * @brief Gets the track name
     * @return Const reference to the track name
     */
    const std::wstring& getName() const { return m_name; }

    /**
     * @brief Sets the track name
     * @param name New track name
     */
    void setName(const std::wstring& name) { m_name = name; }
    ///@}

    /** @name Volume and Pan */
    ///@{

    /**
     * @brief Gets the track volume
     * @return Volume level (1.0 = unity gain)
     */
    float getVolume() const { return m_volume; }

    /**
     * @brief Sets the track volume
     * @param volume Volume level (0.0 to ~2.0)
     */
    void setVolume(float volume);

    /**
     * @brief Gets the pan position
     * @return Pan value (-1.0 = left, 0.0 = center, 1.0 = right)
     */
    float getPan() const { return m_pan; }

    /**
     * @brief Sets the pan position
     * @param pan Pan value (-1.0 to 1.0)
     */
    void setPan(float pan);
    ///@}

    /** @name EQ Controls
     *  3-band equalizer with +/-12 dB range
     */
    ///@{

    /**
     * @brief Gets low frequency EQ gain
     * @return Gain in dB (-12 to +12)
     */
    float getEQLow() const { return m_eqLow; }

    /**
     * @brief Sets low frequency EQ gain
     * @param gain Gain in dB (clamped to -12 to +12)
     */
    void setEQLow(float gain) { m_eqLow = std::clamp(gain, -12.0f, 12.0f); }

    /**
     * @brief Gets mid frequency EQ gain
     * @return Gain in dB (-12 to +12)
     */
    float getEQMid() const { return m_eqMid; }

    /**
     * @brief Sets mid frequency EQ gain
     * @param gain Gain in dB (clamped to -12 to +12)
     */
    void setEQMid(float gain) { m_eqMid = std::clamp(gain, -12.0f, 12.0f); }

    /**
     * @brief Gets high frequency EQ gain
     * @return Gain in dB (-12 to +12)
     */
    float getEQHigh() const { return m_eqHigh; }

    /**
     * @brief Sets high frequency EQ gain
     * @param gain Gain in dB (clamped to -12 to +12)
     */
    void setEQHigh(float gain) { m_eqHigh = std::clamp(gain, -12.0f, 12.0f); }
    ///@}

    /** @name Track State */
    ///@{

    /**
     * @brief Checks if the track is muted
     * @return true if muted
     */
    bool isMuted() const { return m_muted; }

    /**
     * @brief Sets the mute state
     * @param muted true to mute the track
     */
    void setMuted(bool muted) { m_muted = muted; }

    /**
     * @brief Checks if the track is soloed
     * @return true if soloed
     */
    bool isSolo() const { return m_solo; }

    /**
     * @brief Sets the solo state
     * @param solo true to solo the track
     */
    void setSolo(bool solo) { m_solo = solo; }

    /**
     * @brief Checks if the track is armed for recording
     * @return true if armed
     */
    bool isArmed() const { return m_armed; }

    /**
     * @brief Sets the record arm state
     * @param armed true to arm for recording
     */
    void setArmed(bool armed) { m_armed = armed; }

    /**
     * @brief Checks if the track is visible
     *
     * A track is visible if explicitly set visible OR if it has regions.
     *
     * @return true if the track should be displayed
     */
    bool isVisible() const { return m_visible || !m_regions.empty(); }

    /**
     * @brief Sets explicit visibility
     * @param visible true to force the track visible
     */
    void setVisible(bool visible) { m_visible = visible; }
    ///@}

    /** @name Visual Properties */
    ///@{

    /**
     * @brief Gets the track height in pixels
     * @return Height in pixels (minimum 60)
     */
    int getHeight() const { return m_height; }

    /**
     * @brief Sets the track height
     * @param height Height in pixels (minimum 60)
     */
    void setHeight(int height) { m_height = std::max(60, height); }

    /**
     * @brief Gets the track color
     * @return Color in ARGB format
     */
    uint32_t getColor() const { return m_color; }

    /**
     * @brief Sets the track color
     * @param color Color in ARGB format
     */
    void setColor(uint32_t color) { m_color = color; }
    ///@}

    /** @name Region Management */
    ///@{

    /**
     * @brief Adds a region to the track
     * @param region The region to add
     */
    void addRegion(const TrackRegion& region);

    /**
     * @brief Removes a region from the track
     * @param index Index of the region to remove
     */
    void removeRegion(size_t index);

    /**
     * @brief Gets read-only access to regions
     * @return Const reference to the region vector
     */
    const std::vector<TrackRegion>& getRegions() const { return m_regions; }

    /**
     * @brief Gets mutable access to regions
     * @return Reference to the region vector
     */
    std::vector<TrackRegion>& getRegions() { return m_regions; }
    ///@}

    /** @name Audio Processing */
    ///@{

    /**
     * @brief Gets audio samples at a specific time
     *
     * Used by the audio engine during mixing to get this track's
     * contribution at a specific point in time.
     *
     * @param time Time position in seconds
     * @param leftOut Output pointer for left channel sample
     * @param rightOut Output pointer for right channel sample
     * @param sampleRate Sample rate for interpolation
     */
    void getAudioAtTime(double time, float* leftOut, float* rightOut,
                        uint32_t sampleRate) const;
    ///@}

    /** @name VU Metering */
    ///@{

    /**
     * @brief Gets the current peak level
     * @return Peak level (0.0 to 1.0)
     */
    float getPeakLevel() const { return m_peakLevel; }

    /**
     * @brief Sets the peak level directly
     * @param level Peak level (clamped to 0.0-1.0)
     */
    void setPeakLevel(float level) { m_peakLevel = std::max(0.0f, std::min(1.0f, level)); }

    /**
     * @brief Updates peak level with decay
     *
     * Updates the peak level, applying decay for VU meter animation.
     *
     * @param level New peak level to consider
     */
    void updatePeakLevel(float level);
    ///@}

private:
    /**
     * @brief Updates cached gain values
     *
     * Recalculates left/right channel gains when volume or pan changes.
     */
    void updateGains();

    std::wstring m_name;                    ///< Track name
    float m_volume = 1.0f;                  ///< Volume (1.0 = unity)
    float m_pan = 0.0f;                     ///< Pan (-1.0 left to 1.0 right)
    float m_eqLow = 0.0f;                   ///< Low EQ gain (-12 to +12 dB)
    float m_eqMid = 0.0f;                   ///< Mid EQ gain (-12 to +12 dB)
    float m_eqHigh = 0.0f;                  ///< High EQ gain (-12 to +12 dB)
    bool m_muted = false;                   ///< Mute state
    bool m_solo = false;                    ///< Solo state
    bool m_armed = false;                   ///< Record arm state
    bool m_visible = false;                 ///< Explicit visibility flag

    int m_height = 100;                     ///< Track height in pixels
    uint32_t m_color = 0xFF4A90D9;          ///< Track color (ARGB)

    std::vector<TrackRegion> m_regions;     ///< Audio regions on this track

    // Cached gain values (updated when volume or pan changes)
    mutable float m_cachedLeftGain = 1.0f;  ///< Cached left channel gain
    mutable float m_cachedRightGain = 1.0f; ///< Cached right channel gain

    // Audio metering
    mutable float m_peakLevel = 0.0f;       ///< Current peak level (0.0 to 1.0)
};
