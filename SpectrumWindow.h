/**
 * @file SpectrumWindow.h
 * @brief Spectrum analyzer and graphic EQ window
 *
 * This file contains the SpectrumWindow class which provides real-time
 * frequency spectrum visualization and a 12-band graphic equalizer for
 * audio processing.
 */

#pragma once
#include "D2DWindow.h"
#include <vector>
#include <complex>
#include <mutex>
#include <array>

/**
 * @class SpectrumWindow
 * @brief Real-time spectrum analyzer with 12-band graphic EQ
 *
 * SpectrumWindow provides two main features:
 *
 * **Spectrum Analyzer:**
 * - Real-time FFT-based frequency analysis
 * - 12-band display showing frequency content
 * - Peak hold indicators with decay
 * - Logarithmic frequency scale
 *
 * **Graphic Equalizer:**
 * - 12 bands at ISO standard frequencies
 * - +/-12 dB gain range per band
 * - Interactive slider controls
 * - Real-time audio processing via biquad filters
 *
 * The window uses Direct2D for smooth, hardware-accelerated rendering
 * and supports real-time audio processing without dropouts.
 *
 * @note This window hides instead of closing when the close button
 *       is clicked, preserving EQ settings.
 *
 * @see D2DWindow, AudioEngine, MainWindow
 */
class SpectrumWindow : public D2DWindow {
public:
    /**
     * @brief Constructs the spectrum window
     *
     * Initializes FFT buffers, band frequency ranges, and twiddle factors.
     */
    SpectrumWindow();

    /**
     * @brief Destructor
     */
    ~SpectrumWindow() override;

    /** @name Spectrum Analysis */
    ///@{

    /**
     * @brief Updates the spectrum display with new audio samples
     *
     * Performs FFT analysis on the provided samples and updates
     * the band values for display.
     *
     * @param samples Pointer to audio sample data (mono or interleaved stereo)
     * @param sampleCount Number of samples
     * @param sampleRate Sample rate in Hz
     */
    void updateSpectrum(const float* samples, size_t sampleCount, int sampleRate);

    /**
     * @brief Clears the spectrum display
     *
     * Resets all band values and peaks to zero.
     */
    void clear();
    ///@}

    /** @name Equalizer */
    ///@{

    /**
     * @brief Gets the EQ gains for all bands
     * @return Const reference to array of 12 gain values in dB (-12 to +12)
     */
    const std::array<float, 12>& getEQGains() const { return m_eqGains; }

    /**
     * @brief Applies EQ processing to an audio buffer
     *
     * Processes the audio through the 12-band biquad filter bank.
     *
     * @param samples Pointer to interleaved stereo samples (modified in place)
     * @param frameCount Number of frames (sample pairs)
     * @param sampleRate Sample rate in Hz
     */
    void applyEQ(float* samples, size_t frameCount, int sampleRate);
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
    /** @name FFT Implementation */
    ///@{

    /**
     * @brief Performs FFT analysis on audio samples
     * @param samples Input samples
     */
    void performFFT(const std::vector<float>& samples);

    /**
     * @brief Cooley-Tukey FFT implementation
     * @param buffer Complex sample buffer (modified in place)
     * @param inverse true for inverse FFT
     */
    void fft(std::vector<std::complex<float>>& buffer, bool inverse = false);

    /**
     * @brief Calculates band magnitudes from FFT results
     */
    void calculateBands();
    ///@}

    /**
     * @struct BiquadFilter
     * @brief Second-order IIR filter for EQ processing
     *
     * Implements a biquad filter with stereo state variables.
     * Used for peaking EQ at each frequency band.
     */
    struct BiquadFilter {
        float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f;  ///< Numerator coefficients
        float a1 = 0.0f, a2 = 0.0f;              ///< Denominator coefficients
        float z1_L = 0.0f, z2_L = 0.0f;          ///< Left channel state
        float z1_R = 0.0f, z2_R = 0.0f;          ///< Right channel state

        /**
         * @brief Calculates coefficients for a peaking EQ filter
         * @param centerFreq Center frequency in Hz
         * @param gainDB Gain in dB
         * @param Q Quality factor (bandwidth)
         * @param sampleRate Sample rate in Hz
         */
        void calculatePeakingEQ(float centerFreq, float gainDB, float Q, float sampleRate);

        /**
         * @brief Processes a single sample through the filter
         * @param input Input sample
         * @param z1 First state variable (modified)
         * @param z2 Second state variable (modified)
         * @return Filtered output sample
         */
        float process(float input, float& z1, float& z2);
    };

    /** @name Filter Management */
    ///@{
    void updateFilters();                        ///< Recalculates filter coefficients
    ///@}

    /** @name UI Interaction */
    ///@{
    int getSliderAtPosition(int x, int y);       ///< Hit-tests EQ sliders
    float getGainFromY(int y);                   ///< Converts Y position to gain value
    ///@}

    /** @name Constants */
    ///@{
    static constexpr int FFT_SIZE = 4096;        ///< FFT window size
    static constexpr int NUM_BANDS = 12;         ///< Number of EQ bands
    static constexpr float MIN_FREQ = 20.0f;     ///< Minimum display frequency (Hz)
    static constexpr float MAX_FREQ = 20000.0f;  ///< Maximum display frequency (Hz)

    /// @brief ISO standard graphic EQ center frequencies (Hz)
    static constexpr std::array<float, 12> BAND_FREQUENCIES = {
        31.5f, 63.0f, 125.0f, 250.0f, 500.0f, 1000.0f,
        2000.0f, 4000.0f, 8000.0f, 16000.0f, 20000.0f, 20000.0f
    };
    ///@}

    // FFT and spectrum data
    std::vector<std::complex<float>> m_fftBuffer;  ///< FFT working buffer
    std::vector<float> m_magnitudes;               ///< FFT magnitude results
    std::vector<float> m_bandValues;               ///< Current band values (0.0 to 1.0)
    std::vector<float> m_bandPeaks;                ///< Peak values for each band
    std::vector<float> m_bandFreqs;                ///< Center frequency for each band

    std::vector<float> m_audioSampleBuffer;        ///< Pre-allocated stereo-to-mono buffer

    /**
     * @struct BandRange
     * @brief Frequency range for a spectrum band
     */
    struct BandRange {
        float freqStart;    ///< Lower frequency bound
        float freqEnd;      ///< Upper frequency bound
    };
    std::array<BandRange, NUM_BANDS> m_bandRanges;  ///< Pre-computed band ranges

    std::vector<std::vector<std::complex<float>>> m_twiddleFactors;  ///< Pre-computed FFT factors

    // EQ data
    std::array<float, NUM_BANDS> m_eqGains;        ///< Gain per band in dB (-12 to +12)
    std::array<BiquadFilter, NUM_BANDS> m_filters; ///< Biquad filter per band
    bool m_filtersInitialized = false;             ///< Filters have been calculated

    // UI interaction
    int m_draggedSlider = -1;                      ///< Slider being dragged (-1 = none)
    bool m_isDragging = false;                     ///< Currently dragging a slider

    std::mutex m_dataMutex;                        ///< Protects spectrum data
    int m_sampleRate = 44100;                      ///< Current sample rate

    /** @name Smoothing Constants */
    ///@{
    static constexpr float PEAK_DECAY = 0.95f;     ///< Peak indicator decay rate
    static constexpr float SMOOTHING = 0.7f;       ///< Band value smoothing factor
    static constexpr float Q_FACTOR = 1.414f;      ///< EQ filter Q (bandwidth)
    ///@}
};
