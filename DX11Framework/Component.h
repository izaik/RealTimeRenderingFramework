#pragma once
#include <d3d11_4.h>
#include <DirectXMath.h>
#include <wrl.h>

using namespace DirectX;
using Microsoft::WRL::ComPtr;

struct TransformComponent {
	float x = 0.0f;
	float y = 0.0f;
	float z = 0.0f;
};

struct VelocityComponent {
	float dx = 0.0f;
	float dy = 0.0f;
	float dz = 0.0f;
};

struct DirectionalLightComponent
{
	XMFLOAT4 Diffuse;
	XMFLOAT4 Ambient;
	XMFLOAT4 Specular;
	XMFLOAT3 Direction;
};

// TODO: add mesh component
// TODO: add texture component
// TODO: add rotation component
// TODO: add translation component
// TODO: add scaling component
// TODO: add parent component
