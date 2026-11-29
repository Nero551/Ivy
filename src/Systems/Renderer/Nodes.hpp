#pragma once
#include "ECS/Entity.hpp"
#include "ECS/EntityComponentSystem.hpp"
#include "Systems/Nodes.hpp"
#include "Systems/Renderer/Components.hpp"
#include "Systems/Renderer/ProjectionMode.hpp"
namespace Ivy
{
struct Camera2D
{
    using ComponentCombo = ExtendComponents<Node2D::ComponentCombo, CMP::Camera>;
    static ECS::Entity& Create(ECS::EntityComponentSystem& ecs)
    {
        ECS::Entity& entity = ecs.CreateEntity();
        std::get<ECS::Component<CMP::Camera>>(ecs.Query.SetArchetype<ComponentCombo>(entity)).ProjectionMode =
            ProjectionMode::Orthographic;
        return entity;
    }
};

struct Camera3D
{
    using ComponentCombo = ExtendComponents<Node3D::ComponentCombo, CMP::Camera>;
    static ECS::Entity& Create(ECS::EntityComponentSystem& ecs)
    {
        ECS::Entity& entity = ecs.CreateEntity();
        auto& camComp = std::get<ECS::Component<CMP::Camera>>(ecs.Query.SetArchetype<ComponentCombo>(entity));
        camComp.ProjectionMode = ProjectionMode::Perspective;
        camComp.Near = 0.1f;
        camComp.Far = 100.0f;
        return entity;
    }
};

struct Light3D
{
    using ComponentCombo = ExtendComponents<Node3D::ComponentCombo, CMP::Light>;
    static ECS::Entity& Create(ECS::EntityComponentSystem& ecs)
    {
        ECS::Entity& entity = ecs.CreateEntity();
        ecs.Query.SetArchetype<ComponentCombo>(entity);
        return entity;
    }
};

struct MeshInstance2D
{
    using ComponentCombo = ExtendComponents<Node2D::ComponentCombo, CMP::Material, CMP::Mesh>;
    static ECS::Entity& Create(ECS::EntityComponentSystem& ecs)
    {
        ECS::Entity& entity = ecs.CreateEntity();
        ecs.Query.SetArchetype<ComponentCombo>(entity);
        return entity;
    }
};

struct MeshInstance3D
{
    using ComponentCombo = ExtendComponents<Node3D::ComponentCombo, CMP::Material, CMP::Mesh>;
    static ECS::Entity& Create(ECS::EntityComponentSystem& ecs)
    {
        ECS::Entity& entity = ecs.CreateEntity();
        ecs.Query.SetArchetype<ComponentCombo>(entity);
        return entity;
    }
};
} // namespace Ivy
