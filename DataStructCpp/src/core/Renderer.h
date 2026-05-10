#pragma once

#include <d3d11.h>
#include <wrl/client.h>
#include <vector>

using Microsoft::WRL::ComPtr;

struct Vertex
{
    float x, y, z;
    float r, g, b, a;
};

class Renderer
{
public:
    bool Init(ID3D11Device* device, ID3D11DeviceContext* context);
    void Shutdown();

    void DrawRect(float x, float y, float w, float h, float r, float g, float b, float a);
    void Flush();

private:
    bool CreateShaders();
    bool CreateVertexBuffer(UINT maxVertices);

private:
    ID3D11Device*        m_device  = nullptr;
    ID3D11DeviceContext* m_context = nullptr;

    ComPtr<ID3D11VertexShader> m_vs;
    ComPtr<ID3D11PixelShader>  m_ps;
    ComPtr<ID3D11InputLayout>  m_inputLayout;
    ComPtr<ID3D11Buffer>       m_vertexBuffer;
    ComPtr<ID3D11Buffer>       m_screenBuffer;

    UINT m_maxVertices = 0;

    std::vector<Vertex> m_batch;
};
