/**
 * @file AudioEngine.h
 * @brief Audio playback and recording engine for WavPlayer
 *
 * This file contains the AudioEngine class for audio I/O, the AudioClip class
 * for storing audio data, and the AudioFormat struct for audio parameters.
 * The engine uses Windows Multimedia APIs (waveOut/waveIn) for audio streaming.
 */

#pragma once
#include <Windows.h>
#include <mmsystem.h>
#include <vector>
#include <string>
#include <functional>
#include <atomic>
#include <cstdint>
#include <memory>
#include <mutex>
#include <chrono>

// Forward declaration
class Track;

/**
 * @struct AudioFormat
 * @brief Describes the format of audio data
 *
 * Contains the basic parameters needed to interpret audio sample data:
 * number of channels, sample rate, and bit depth.
 */
struct AudioFormat {
    uint16_t channels = 2;          ///< Number of audio channels (1=mono, 2=stereo)
    uint32_t sampleRate = 44100;    ///< Sample rate in Hz
    uint16_t bitsPerSample = 16;    ///< Bits per sample (8, 16, 24, or 32)

    /**
     * @brief Gets bytes per sample
     * @return Bytes needed for one sample value (bitsPerSample / 8)
     */
    uint32_t bytesPerSample() const { return bitsPerSample / 8; }

    /**
     * @brief Gets bytes per frame (all channels for one time point)
     * @return Bytes for one complete frame
     */
    uint32_t bytesPerFrame() const { return bytesPerSample() * channels; }
};

/**
 * @class AudioClip
 * @brief Container for audio sample data
 *
 * AudioClip stores audio samples in normalized floating-point format (-1.0 to 1.0)
 * and provides methods for loading/saving WAV files and generating waveform
 * display data. It includes a caching mechanism for efficient waveform rendering.
 *
 * @note Samples are stored interleaved for multi-channel audio (L,R,L,R,...)
 */
class AudioClip {
public:
    /**
     * @brief Loads audio from a WAV file
     * @param filename Path to the WAV file
     * @return true if loaded successfully
     */
    bool loadFromFile(const std::wstring& filename);

    /**
     * @brief Saves audio to a WAV file
     * @param filename Path for the output file
     * @return true if saved successfully
     */
    bool saveToFile(const std::wstring& filename) const;

    /**
     * @brief Gets read-only access to the sample data
     * @return Const reference to the sample vector
     */
    const std::vector<float>& getSamples() const { return m_samples; }

    /**
     * @brief Gets writable access to the sample data
     * @return Reference to the sample vector
     */
    std::vector<float>& getSamplesWritable() { return m_samples; }

    /**
     * @brief Gets the audio format
     * @return Const reference to the AudioFormat
     */
    const AudioFormat& getFormat() const { return m_format; }

    /**
     * @brief Sets the audio format
     * @param format The new audio format
     */
    void setFormat(const AudioFormat& format) { m_format = format; }

    /**
     * @brief Gets the clip duration in seconds
     * @return Duration based on sample count and sample rate
     */
    double getDuration() const;

    /**
     * @brief Gets the number of sample frames
     * @return Total samples divided by number of channels
     */
    size_t getSampleCount() const { return m_samples.size() / m_format.channels; }

    /**
     * @brief Generates waveform data for display
     *
     * Returns min/max pairs for each block of samples, suitable for
     * drawing waveform overviews. Results are cached for performance.
     *
     * @param numBlocks Number of data points to generate
     * @param startTime Start time in seconds (relative to clip start)
     * @param endTime End time in seconds (-1 for end of clip)
     * @return Vector of (min, max) pairs for each block
     */
    std::vector<std::pair<float, float>> getWaveformData(size_t numBlocks,
                                                          double startTime = 0.0,
                                                          double endTime = -1.0) const;

    /**
     * @brief Invalidates the waveform cache
     *
     * Call this when audio data changes to force recalculation
     * of waveform display data.
     */
    void invalidateWaveformCache() const;

private:
    std::vector<float> m_samples;   ///< Sample data normalized to [-1.0, 1.0]
    AudioFormat m_format;            ///< Audio format parameters
    std::wstring m_filename;         ///< Source filename

    /// @brief Cache structure for waveform display data
    mutable struct WaveformCache {
        std::vector<std::pair<float, float>> data;  ///< Cached min/max pairs
        size_t numBlocks = 0;                        ///< Number of blocks cached
        double startTime = 0.0;                      ///< Cache start time
        double endTime = 0.0;                        ///< Cache end time
        bool valid = false;                          ///< Cache validity flag
    } m_waveformCache;
};

/**
 * @class AudioEngine
 * @brief Manages audio playback and recording
 *
 * AudioEngine provides real-time audio playback and recording using the
 * Windows Multimedia API. It supports:
 * - Multi-track mixing with volume, pan, and mute/solo
 * - Recording from microphone to AudioClip
 * - Spectrum analysis callbacks for visualization
 * - EQ processing callbacks
 * - Master volume control with VU metering
 *
 * The engine uses double-buffering for glitch-free audio streaming.
 *
 * @note Thread-safe for concurrent access from audio callback threads.
 *
 * @see AudioClip, Track
 */
class AudioEngine {
public:
    /// @brief Callback for playback position updates
    using PositionCallback = std::function<void(double positionSeconds)>;

    /// @brief Callback when recording completes
    using RecordingCallback = std::function<void(std::shared_ptr<AudioClip> recordedClip)>;

    /// @brief Callback for spectrum analysis data
    using SpectrumCallback = std::function<void(const float* samples, size_t sampleCount, int sampleRate)>;

    /// @brief Callback for EQ processing
    using EQCallback = std::function<void(float* samples, size_t frameCount, int sampleRate)>;

    /**
     * @brief Constructs an AudioEngine
     */
    AudioEngine();

    /**
     * @brief Destroys the AudioEngine and releases audio resources
     */
    ~AudioEngine();

    /**
     * @brief Initializes the audio engine
     * @param sampleRate Sample rate in Hz (default 44100)
     * @param channels Number of channels (default 2)
     * @return true if initialization succeeded
     */
    bool initialize(uint32_t sampleRate = 44100, uint16_t channels = 2);

    /**
     * @brief Shuts down the audio engine and releases resources
     */
    void shutdown();

    /** @name Transport Controls
     *  Methods for controlling playback
     */
    ///@{

    /**
     * @brief Starts or resumes playback
     * @return true if playback started successfully
     */
    bool play();

    /**
     * @brief Pauses playback
     */
    void pause();

    /**
     * @brief Stops playback
     */
    void stop();

    /**
     * @brief Seeks to a position
     * @param seconds Position in seconds from start
     */
    void setPosition(double seconds);

    /**
     * @brief Gets the current playback position
     * @return Position in seconds
     */
    double getPosition() const;

    /**
     * @brief Gets the total duration
     * @return Duration in seconds
     */
    double getDuration() const;

    /**
     * @brief Checks if currently playing
     * @return true if playing
     */
    bool isPlaying() const { return m_isPlaying; }
    ///@}

    /** @name Recording Controls
     *  Methods for audio recording
     */
    ///@{

    /**
     * @brief Starts recording from the input device
     * @return true if recording started successfully
     */
    bool startRecording();

    /**
     * @brief Stops recording
     */
    void stopRecording();

    /**
     * @brief Checks if currently recording
     * @return true if recording
     */
    bool isRecording() const { return m_isRecording; }

    /**
     * @brief Gets the recorded audio clip
     * @return Shared pointer to the recorded AudioClip
     */
    std::shared_ptr<AudioClip> getRecordedClip();
    ///@}

    /** @name Input Device Management */
    ///@{

    /**
     * @brief Gets list of available audio input devices
     * @return Vector of device names
     */
    static std::vector<std::wstring> getInputDevices();

    /**
     * @brief Sets the input device for recording
     * @param deviceIndex Index of the device (0 = default)
     * @return true if device was set successfully
     */
    bool setInputDevice(int deviceIndex);

    /**
     * @brief Gets the current input device index
     * @return Device index
     */
    int getInputDevice() const { return m_inputDeviceIndex; }
    ///@}

    /** @name Track Management */
    ///@{

    /**
     * @brief Sets the tracks to mix during playback
     * @param tracks Pointer to the track vector (owned externally)
     */
    void setTracks(std::vector<std::shared_ptr<Track>>* tracks);

    /**
     * @brief Sets the project duration
     * @param duration Duration in seconds
     */
    void setDuration(double duration) { m_duration = duration; }
    ///@}

    /** @name Single Clip Playback
     *  Legacy support for simple single-clip playback
     */
    ///@{

    /**
     * @brief Sets a single clip for playback
     * @param clip The audio clip to play
     */
    void setClip(std::shared_ptr<AudioClip> clip);

    /**
     * @brief Gets the current playback clip
     * @return Shared pointer to the clip
     */
    std::shared_ptr<AudioClip> getClip() const { return m_clip; }
    ///@}

    /** @name Volume Control */
    ///@{

    /**
     * @brief Sets the master volume
     * @param volume Volume level (0.0 = silent, 1.0 = full)
     */
    void setVolume(float volume);

    /**
     * @brief Gets the master volume
     * @return Current volume level
     */
    float getVolume() const { return m_volume; }

    /**
     * @brief Gets the current master peak level for VU meters
     * @return Peak level (0.0 to 1.0)
     */
    float getMasterPeakLevel() const { return m_masterPeakLevel.load(); }
    ///@}

    /** @name Input Monitoring */
    ///@{

    /**
     * @brief Enables or disables input monitoring
     * @param enabled true to enable monitoring
     */
    void setInputMonitoring(bool enabled) { m_inputMonitoring = enabled; }

    /**
     * @brief Checks if input monitoring is enabled
     * @return true if monitoring is enabled
     */
    bool getInputMonitoring() const { return m_inputMonitoring; }
    ///@}

    /** @name Callbacks */
    ///@{
    void setPositionCallback(PositionCallback callback) { m_positionCallback = callback; }
    void setRecordingCallback(RecordingCallback callback) { m_recordingCallback = callback; }
    void setSpectrumCallback(SpectrumCallback callback) { m_spectrumCallback = callback; }
    void setEQCallback(EQCallback callback) { m_eqCallback = callback; }
    ///@}

    /** @name Status Queries */
    ///@{

    /**
     * @brief Gets the current playback position in samples
     * @return Sample position
     */
    size_t getPlaybackPosition() const { return m_playbackPosition; }

    /**
     * @brief Gets the engine sample rate
     * @return Sample rate in Hz
     */
    uint32_t getSampleRate() const { return m_waveFormat.nSamplesPerSec; }

    /**
     * @brief Gets the current recording duration
     * @return Recording duration in seconds
     */
    double getRecordingDuration() const;
    ///@}

private:
    // Playback callbacks and helpers
    static void CALLBACK waveOutProc(HWAVEOUT hwo, UINT uMsg,
                                      DWORD_PTR dwInstance, DWORD_PTR dwParam1, DWORD_PTR dwParam2);
    void fillBuffer(WAVEHDR* header);
    void processAudio(int16_t* buffer, size_t frameCount);

    // Recording callbacks and helpers
    static void CALLBACK waveInProc(HWAVEIN hwi, UINT uMsg,
                                     DWORD_PTR dwInstance, DWORD_PTR dwParam1, DWORD_PTR dwParam2);
    void processRecordedBuffer(WAVEHDR* header);
    bool initializeRecording();
    void shutdownRecording();

    // Playback members
    HWAVEOUT m_waveOut = nullptr;                    ///< Output device handle
    WAVEFORMATEX m_waveFormat = {};                  ///< Audio format

    static constexpr int NUM_BUFFERS = 3;            ///< Number of playback buffers
    static constexpr int BUFFER_SIZE_FRAMES = 2048;  ///< Frames per buffer
    WAVEHDR m_headers[NUM_BUFFERS] = {};             ///< Buffer headers
    std::vector<int16_t> m_buffers[NUM_BUFFERS];     ///< Audio buffers

    std::shared_ptr<AudioClip> m_clip;               ///< Single clip for playback
    std::vector<std::shared_ptr<Track>>* m_tracks = nullptr;  ///< Tracks for mixing
    mutable std::mutex m_tracksMutex;                ///< Protects m_tracks access
    double m_duration = 0.0;                         ///< Project duration
    std::atomic<size_t> m_playbackPosition{0};       ///< Current playback position
    std::atomic<bool> m_isPlaying{false};            ///< Playing state
    std::atomic<bool> m_isPaused{false};             ///< Paused state
    std::atomic<float> m_volume{1.0f};               ///< Master volume
    std::atomic<float> m_masterPeakLevel{0.0f};      ///< VU meter level

    std::vector<float> m_floatConversionBuffer;      ///< Buffer for format conversion

    // Recording members
    HWAVEIN m_waveIn = nullptr;                      ///< Input device handle
    static constexpr int NUM_RECORD_BUFFERS = 4;     ///< Number of recording buffers
    static constexpr int RECORD_BUFFER_SIZE_FRAMES = 4096;  ///< Frames per record buffer
    WAVEHDR m_recordHeaders[NUM_RECORD_BUFFERS] = {};
    std::vector<int16_t> m_recordBuffers[NUM_RECORD_BUFFERS];

    std::vector<float> m_recordedSamples;            ///< Accumulated recorded samples
    std::vector<float> m_pendingSamples;             ///< Buffer during stop
    mutable std::mutex m_recordMutex;                ///< Protects recording data
    std::atomic<bool> m_isRecording{false};          ///< Recording state
    std::atomic<bool> m_isStopping{false};           ///< Stopping flag
    std::atomic<bool> m_inputMonitoring{false};      ///< Monitoring enabled
    int m_inputDeviceIndex = 0;                      ///< Selected input device

    // Callbacks
    PositionCallback m_positionCallback;
    RecordingCallback m_recordingCallback;
    SpectrumCallback m_spectrumCallback;
    EQCallback m_eqCallback;

    std::chrono::steady_clock::time_point m_playbackStartTime;
    bool m_playbackStarted = false;

    // Input monitoring
    std::vector<float> m_inputMonitorBuffer;
    std::atomic<size_t> m_inputMonitorWritePos{0};
    std::atomic<size_t> m_inputMonitorReadPos{0};
    static constexpr size_t INPUT_MONITOR_BUFFER_SIZE = 8192;
};
