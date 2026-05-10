#pragma once

#include "Renderer.h"
#include "VisualizerBase.h"
#include "AlgorithmResult.h"
#include "../sort/BubbleSortVisualizer.h"
#include "../sort/SelectionSortVisualizer.h"
#include "../sort/InsertionSortVisualizer.h"
#include "../sort/HeapSortVisualizer.h"
#include "../sort/QuickSortVisualizer.h"
#include "AnimationController.h"
#include <Windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <wrl/client.h>

using Microsoft::WRL::ComPtr;

class Application
{
public:
    Application() = default;
    ~Application() = default;

    bool Init(HINSTANCE hInstance, int nCmdShow);
    void Run();
    void Shutdown();

    static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

private:
    Renderer m_renderer;

    bool InitWindow(HINSTANCE hInstance, int nCmdShow);
    bool InitDX11();
    bool InitImGui();

    void BeginFrame();
    void EndFrame();
    void RenderUI();

private:
    BubbleSortVisualizer m_bubble;
    SelectionSortVisualizer m_selection;
    InsertionSortVisualizer m_insertion;
    HeapSortVisualizer m_heap;
	QuickSortVisualizer m_quick;

    VisualizerBase* m_current = nullptr;

    HWND m_hwnd = nullptr;
    int  m_width = 1280;
    int  m_height = 720;

	AlgorithmResult m_result;
    float m_sortElapsed = 0.0f;
    bool m_showResult = false;

    ComPtr<ID3D11Device>           m_device;
    ComPtr<ID3D11DeviceContext>    m_context;
    ComPtr<IDXGISwapChain>         m_swapChain;
    ComPtr<ID3D11RenderTargetView> m_rtv;

    bool m_running = true;
    float m_deltaTime = 0.0f;
    AnimationController m_anim;

    LARGE_INTEGER m_lastTime;
	LARGE_INTEGER m_frequency;
};