/**
 * @file Application.h
 * @brief Main application singleton class for WavPlayer
 *
 * This file contains the Application class which serves as the entry point
 * and central manager for the WavPlayer digital audio workstation application.
 * It implements the singleton pattern and manages Direct2D/DirectWrite factories
 * and the main application window.
 */

#pragma once
#include <Windows.h>
#include <d2d1.h>
#include <dwrite.h>
#include <string>
#include <memory>
#include <numeric>

#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")
#pragma comment(lib, "winmm.lib")

// Forward declarations
class MainWindow;

/**
 * @class Application
 * @brief Singleton class managing the application lifecycle and shared resources
 *
 * The Application class is responsible for:
 * - Initializing and shutting down Direct2D and DirectWrite factories
 * - Creating and managing the main application window
 * - Running the Windows message loop
 * - Providing access to shared graphics factories for all windows
 *
 * @note This class uses the singleton pattern. Use getInstance() to access it.
 *
 * @example
 * @code
 * int WINAPI WinMain(HINSTANCE hInstance, ...) {
 *     Application& app = Application::getInstance();
 *     if (app.initialize(hInstance)) {
 *         return app.run();
 *     }
 *     return -1;
 * }
 * @endcode
 */
class Application {
public:
    /**
     * @brief Gets the singleton instance of the Application
     * @return Reference to the single Application instance
     */
    static Application& getInstance();

    /**
     * @brief Initializes the application and creates the main window
     *
     * This method initializes Direct2D and DirectWrite factories,
     * creates the main application window, and prepares the application
     * for running.
     *
     * @param hInstance The application instance handle from WinMain
     * @return true if initialization succeeded, false otherwise
     */
    bool initialize(HINSTANCE hInstance);

    /**
     * @brief Runs the main application message loop
     *
     * This method enters the Windows message loop and processes
     * messages until the application is closed.
     *
     * @return The exit code from the message loop (typically wParam from WM_QUIT)
     */
    int run();

    /**
     * @brief Shuts down the application and releases resources
     *
     * Releases Direct2D and DirectWrite factories and performs
     * cleanup operations.
     */
    void shutdown();

    /**
     * @brief Gets the Direct2D factory for creating render targets
     * @return Pointer to the ID2D1Factory, or nullptr if not initialized
     */
    ID2D1Factory* getD2DFactory() const { return m_d2dFactory; }

    /**
     * @brief Gets the DirectWrite factory for creating text formats
     * @return Pointer to the IDWriteFactory, or nullptr if not initialized
     */
    IDWriteFactory* getDWriteFactory() const { return m_dwriteFactory; }

    /**
     * @brief Gets the application instance handle
     * @return The HINSTANCE passed to WinMain
     */
    HINSTANCE getHInstance() const { return m_hInstance; }

private:
    /** @brief Private constructor for singleton pattern */
    Application() = default;

    /** @brief Destructor - releases COM resources */
    ~Application();

    /** @brief Deleted copy constructor */
    Application(const Application&) = delete;

    /** @brief Deleted assignment operator */
    Application& operator=(const Application&) = delete;

    HINSTANCE m_hInstance = nullptr;              ///< Application instance handle
    ID2D1Factory* m_d2dFactory = nullptr;         ///< Direct2D factory for graphics
    IDWriteFactory* m_dwriteFactory = nullptr;    ///< DirectWrite factory for text
    std::unique_ptr<MainWindow> m_mainWindow;     ///< The main application window
};
