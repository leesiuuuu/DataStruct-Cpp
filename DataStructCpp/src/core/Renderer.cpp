#include "Renderer.h"
#include <d3dcompiler.h>

bool Renderer::Init(ID3D11Device* device, ID3D11DeviceContext* context)
{
	m_device = device;
	m_context = context;
	if (!CreateShaders()) return false;
	if (!CreateVertexBuffer(10000)) return false;
	return true;
}

void Renderer::Shutdown()
{
	m_vs.Reset();
	m_ps.Reset();
	m_inputLayout.Reset();
	m_vertexBuffer.Reset();
	m_batch.clear();
}

bool Renderer::CreateShaders()
{
	const char* vsSource = R"(
		cbuffer ScreenBuffer : register(b0) {
			float2 screenSize;
		};

        struct VS_IN  { float3 pos : POSITION; float4 col : COLOR; };
        struct VS_OUT { float4 pos : SV_POSITION; float4 col : COLOR; };

        VS_OUT VSMain(VS_IN v) {
            VS_OUT o;
			float2 ndc;
			ndc.x = (v.pos.x / screenSize.x) * 2.0 - 1.0;
			ndc.y = -(v.pos.y / screenSize.y) * 2.0 + 1.0;
            o.pos = float4(ndc, 0.0, 1.0);
            o.col = v.col;
            return o;
        }
    )";

	const char* psSource = R"(
        float4 PSMain(float4 pos : SV_POSITION, float4 col : COLOR) : SV_TARGET {
            return col;
        }
    )";

	ID3DBlob* vsBlob = nullptr;
	ID3DBlob* psBlob = nullptr;

	HRESULT hr = D3DCompile(vsSource, strlen(vsSource), nullptr, nullptr, nullptr, "VSMain", "vs_5_0", 0, 0, &vsBlob, nullptr);
	if (FAILED(hr)) return false;
	hr = D3DCompile(psSource, strlen(psSource), nullptr, nullptr, nullptr, "PSMain", "ps_5_0", 0, 0, &psBlob, nullptr);
	if (FAILED(hr)) return false;

	m_device->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, &m_vs);
	m_device->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, &m_ps);

	D3D11_INPUT_ELEMENT_DESC layout[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT,    0,  0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "COLOR",    0, DXGI_FORMAT_R32G32B32A32_FLOAT,  0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};
	m_device->CreateInputLayout(layout, 2, vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), &m_inputLayout);

	D3D11_BUFFER_DESC cbd = {};
	cbd.ByteWidth = sizeof(float) * 4;
	cbd.Usage = D3D11_USAGE_DEFAULT;
	cbd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;

	float screenSize[4] = { 1280.0f, 720.0f, 0.0f, 0.0f };
	D3D11_SUBRESOURCE_DATA initData = {};
	initData.pSysMem = screenSize;

	m_device->CreateBuffer(&cbd, &initData, &m_screenBuffer);

	vsBlob->Release();
	psBlob->Release();
	return true;
}

bool Renderer::CreateVertexBuffer(UINT maxVertices)
{
	m_maxVertices = maxVertices;
	D3D11_BUFFER_DESC bd = {};
	bd.Usage = D3D11_USAGE_DYNAMIC;
	bd.ByteWidth = sizeof(Vertex) * m_maxVertices;
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	HRESULT hr = m_device->CreateBuffer(&bd, nullptr, &m_vertexBuffer);
	return SUCCEEDED(hr);
}

void Renderer::DrawRect(float x, float y, float w, float h, float r, float g, float b, float a)
{
	m_batch.push_back({ x,     y,     0.0f, r, g, b, a });
	m_batch.push_back({ x + w, y,     0.0f, r, g, b, a });
	m_batch.push_back({ x + w, y + h, 0.0f, r, g, b, a });
	m_batch.push_back({ x + w, y + h, 0.0f, r, g, b, a });
	m_batch.push_back({ x,     y + h, 0.0f, r, g, b, a });
	m_batch.push_back({ x,     y,     0.0f, r, g, b, a });
}

void Renderer::Flush()
{
	if (m_batch.empty())
		return;

	D3D11_MAPPED_SUBRESOURCE mapped;
	m_context->Map(m_vertexBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
	memcpy(mapped.pData, m_batch.data(), m_batch.size() * sizeof(Vertex));
	m_context->Unmap(m_vertexBuffer.Get(), 0);

	UINT stride = sizeof(Vertex);
	UINT offset = 0;

	D3D11_VIEWPORT vp = {};
	vp.Width = 1280.0f;
	vp.Height = 720.0f;
	vp.MinDepth = 0.0f;	
	vp.MaxDepth = 1.0f;
	m_context->RSSetViewports(1, &vp);

	m_context->IASetVertexBuffers(0, 1, m_vertexBuffer.GetAddressOf(), &stride, &offset);
	m_context->IASetInputLayout(m_inputLayout.Get());
	m_context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	m_context->VSSetShader(m_vs.Get(), nullptr, 0);
	m_context->PSSetShader(m_ps.Get(), nullptr, 0);
	m_context->VSSetConstantBuffers(0, 1, m_screenBuffer.GetAddressOf());

	m_context->Draw(static_cast<UINT>(m_batch.size()), 0);

	m_batch.clear();
}
