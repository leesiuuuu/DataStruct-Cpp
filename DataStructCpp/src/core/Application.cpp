#include "Application.h"

#include <imgui.h>
#include <imgui_impl_win32.h>
#include <imgui_impl_dx11.h>

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND, UINT, WPARAM, LPARAM);

// -------------------------------------------------------
// WndProc
// -------------------------------------------------------
LRESULT CALLBACK Application::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hwnd, msg, wParam, lParam))
        return true;

    switch (msg)
    {
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

// -------------------------------------------------------
// Init
// -------------------------------------------------------
bool Application::Init(HINSTANCE hInstance, int nCmdShow)
{
    if (!InitWindow(hInstance, nCmdShow)) return false;
    if (!InitDX11())                      return false;
    if (!m_renderer.Init(m_device.Get(), m_context.Get())) return false;
    if (!InitImGui())                     return false;

    m_current = &m_bubble;
	m_current->Init();
    QueryPerformanceFrequency(&m_frequency);
	QueryPerformanceCounter(&m_lastTime);

    return true;
}

bool Application::InitWindow(HINSTANCE hInstance, int nCmdShow)
{
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.lpszClassName = L"AlgoVisualizerClass";
    RegisterClassExW(&wc);

    RECT rect = { 0, 0, m_width, m_height };
    AdjustWindowRect(&rect, WS_OVERLAPPEDWINDOW, FALSE);

    m_hwnd = CreateWindowExW(
        0, L"AlgoVisualizerClass", L"Algorithm Visualizer",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        rect.right - rect.left, rect.bottom - rect.top,
        nullptr, nullptr, hInstance, nullptr
    );

    if (!m_hwnd) return false;

    ShowWindow(m_hwnd, nCmdShow);
    UpdateWindow(m_hwnd);
    return true;
}

bool Application::InitDX11()
{
    DXGI_SWAP_CHAIN_DESC sd = {};
    sd.BufferCount = 2;
    sd.BufferDesc.Width = m_width;
    sd.BufferDesc.Height = m_height;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = m_hwnd;
    sd.SampleDesc.Count = 1;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    D3D_FEATURE_LEVEL featureLevel;
    HRESULT hr = D3D11CreateDeviceAndSwapChain(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
        0, nullptr, 0, D3D11_SDK_VERSION,
        &sd, &m_swapChain, &m_device, &featureLevel, &m_context
    );
    if (FAILED(hr)) return false;

    ComPtr<ID3D11Texture2D> backBuffer;
    m_swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer));
    m_device->CreateRenderTargetView(backBuffer.Get(), nullptr, &m_rtv);

    return true;
}

bool Application::InitImGui()
{
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::StyleColorsDark();

    ImGui_ImplWin32_Init(m_hwnd);
    ImGui_ImplDX11_Init(m_device.Get(), m_context.Get());
    return true;
}

// -------------------------------------------------------
// Run
// -------------------------------------------------------
void Application::Run()
{
    MSG msg = {};
    while (m_running)
    {
        while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
            if (msg.message == WM_QUIT)
                m_running = false;
        }

        BeginFrame();
        RenderUI();
        EndFrame();
    }
}

void Application::BeginFrame()
{
    ImGui_ImplDX11_NewFrame();
    ImGui_ImplWin32_NewFrame();
    ImGui::NewFrame();

    float clearColor[4] = { 0.1f, 0.1f, 0.1f, 1.0f };
    m_context->ClearRenderTargetView(m_rtv.Get(), clearColor);
    m_context->OMSetRenderTargets(1, m_rtv.GetAddressOf(), nullptr);

    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
	m_deltaTime = (float)(now.QuadPart - m_lastTime.QuadPart) / m_frequency.QuadPart;
    m_lastTime = now;
}

void Application::EndFrame()
{
    ImGui::Render();
    ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
    m_swapChain->Present(1, 0);
}

void Application::RenderUI()
{
    m_anim.Update(m_deltaTime);
    if (m_anim.Tick() && m_current->state == VisualizerState::Playing)
        m_current->Step();

    if (m_current->state == VisualizerState::Playing)
        m_sortElapsed += m_deltaTime;

    if (m_current->state == VisualizerState::Done && !m_showResult)
    {
        m_anim.Pause();
        m_result.name        = m_current->name;
        m_result.speed       = m_anim.GetSpeed();
        m_result.elapsedTime = m_sortElapsed;
        m_showResult = true;
    }

    m_current->Render(m_renderer);

    ImGui::Begin("Controls");
    ImGui::Text("State Management");

    bool isPlaying = (m_current->state == VisualizerState::Playing);

    if(isPlaying)
		ImGui::BeginDisabled();
	float speed = m_anim.GetSpeed();
    if(ImGui::SliderFloat("Speed", &speed, 0.1f, 10.0f))
		m_anim.SetSpeed(speed);

	if (isPlaying)
		ImGui::EndDisabled();

	ImGui::Text("State: %s", isPlaying ? "Playing" : (m_current->state == VisualizerState::Done) ? "Done" : "Idle");
    ImGui::Text("Algorithm: %s", m_current->name);
    if (ImGui::Button("Play"))
    {
        if (m_current->state != VisualizerState::Done)
        {
            m_current->state = VisualizerState::Playing;
            m_anim.Play();
            m_sortElapsed = 0.0f;
			m_showResult = false;
        }
    }
    if (ImGui::Button("Pause"))
    {
        m_current->state = VisualizerState::Idle;
        m_anim.Pause();
    }
    if (ImGui::Button("Reset"))
    {
		m_current->Reset();
        m_anim.Reset();
		m_showResult = false;
		m_sortElapsed = 0.0f;
    }
    
    ImGui::Separator();
	ImGui::Text("O(n^2)");

    if (isPlaying)
        ImGui::BeginDisabled();

    if (ImGui::Button("Bubble Sort"))
    {
        if (m_current->state != VisualizerState::Playing)
        {
		    m_current = &m_bubble;
		    m_current->Init();
        }
    }
    if (ImGui::Button("Selection Sort"))
    {
        if (m_current->state != VisualizerState::Playing)
        {
            m_current = &m_selection;
            m_current->Init();
        }
    }
    if(ImGui::Button("Insertion Sort"))
    {
        if (m_current->state != VisualizerState::Playing)
        {
            m_current = &m_insertion;
            m_current->Init();
        }
	}

    ImGui::Separator();
	ImGui::Text("O(n log n)");

    if (ImGui::Button("Heap Sort"))
    {
        if (m_current->state != VisualizerState::Playing)
        {
            m_current = &m_heap;
            m_current->Init();
        }
    }
    if (ImGui::Button("Quick Sort"))
    {
        if (m_current->state != VisualizerState::Playing)
        {
            m_current = &m_quick;
            m_current->Init();
        }
    }
    
    if (isPlaying)
        ImGui::EndDisabled();

    ImGui::End();
    
    if (m_showResult)
    {
        ImGui::Begin("Algorithm Result");
        ImGui::Text("Algorithm: %s", m_result.name);
	    ImGui::Text("Speed: %.2f", m_result.speed);
	    ImGui::Text("Time: %.2f seconds", m_result.elapsedTime);
        ImGui::End();
    }
}

// -------------------------------------------------------
// Shutdown
// -------------------------------------------------------
void Application::Shutdown()
{
	m_renderer.Shutdown();

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    m_rtv.Reset();
    m_swapChain.Reset();
    m_context.Reset();
    m_device.Reset();

    DestroyWindow(m_hwnd);
}