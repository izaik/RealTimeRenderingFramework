#pragma once

#include <wrl.h>
#include <typeindex>
#include "nlohmann/json.hpp"
using json = nlohmann::json;
#include "Node.h"
#include "Structures.h"
#include "ResourceManager.h"
#include "ECS.h"

using namespace DirectX;
using Microsoft::WRL::ComPtr;
using namespace std;


// TODO: for an ECS the scene object could hold the arrays for entities, components, and systems within it and manage it
class Scene {
public:
	std::unique_ptr<Node> SceneRoot = nullptr;
	SkyboxNode* SceneSkybox = nullptr;

	std::vector<std::unique_ptr<IComponentPool>> SceneComponentPools; // contains all component pools 

	Scene();
	virtual ~Scene() = default;

	void ParseNodeRecursive(const json& jNode, Node* parentNode,
		ResourceManager* rm, ComPtr<ID3D11Device>& device, ComPtr<ID3D11DeviceContext>& context);
	void UpdateNodeTransformFromJson(const json& jNode, Node* currentNode);
	void LoadSceneFromJson(std::string SceneName,
		ResourceManager* rm, ComPtr<ID3D11Device>& device, ComPtr<ID3D11DeviceContext>& context);
	void DrawScene(RenderContext _RenderContext);
	void UpdateScene(float simpleCount);
};

