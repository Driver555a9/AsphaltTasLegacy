#include "core/rendering/BulletDebugDraw_RenderPipeline.h"

#include "LinearMath/btIDebugDraw.h"
#include "LinearMath/btVector3.h"
#include "Material.h"
#include "core/model/CapsuleModel.h"
#include "core/model/CylinderModel.h"
#include "core/model/Mesh.h"
#include "core/rendering/Texture.h"
#include "core/scene/Scene3D_ObjectBuilder.h"
#include "core/utility/PhysicsUtility.h"
#include "core/model/BoxModel.h"
#include "core/model/SphereModel.h"
#include "core/model/PointsModel.h"

#include "core/utility/Assert.h"
#include "glm/ext/matrix_transform.hpp"
#include <memory>
#include <utility>
#include <vector>

namespace CoreEngine
{
    BulletDebugDraw_RenderPipeline::BulletDebugDraw_RenderPipeline() noexcept 
    { 
        m_draw_lines_pipeline.SetLineThicknessFactor(10.0f);
        CoreEngine::Light light;
        light.m_position   = {0.0f, 0.0f, 0.0f};
        light.m_color      = {1.0f, 1.0f, 1.0f};
        light.m_intensity  = 50.0f;
        light.m_light_mode = CoreEngine::Light::LIGHT_MODE::DIRECT_LIGHT;
        m_pseudo_scene.EmplaceLightSource(light);
        m_static_scene.EmplaceLightSource(light);

        light.m_position  = {0, 0, 500};
        light.m_intensity = 200.0f;
        m_pseudo_scene.EmplaceLightSource(light);
        m_static_scene.EmplaceLightSource(light);
    }

    void BulletDebugDraw_RenderPipeline::drawLine(const btVector3& from, const btVector3& to, const btVector3& color) noexcept
    {
        m_draw_lines_pipeline.EmplaceBackLine(PUtil::ToGlm(from), PUtil::ToGlm(color));
        m_draw_lines_pipeline.EmplaceBackLine(PUtil::ToGlm(to), PUtil::ToGlm(color));
    }


    void BulletDebugDraw_RenderPipeline::drawLine(const btVector3& from, const btVector3& to, const btVector3& from_color, const btVector3& to_color) noexcept
    {
        m_draw_lines_pipeline.EmplaceBackLine(PUtil::ToGlm(from), PUtil::ToGlm(from_color));
        m_draw_lines_pipeline.EmplaceBackLine(PUtil::ToGlm(to), PUtil::ToGlm(to_color));
    }

    void BulletDebugDraw_RenderPipeline::drawSphere(float radius, const btTransform& trans, const btVector3& color) noexcept
    {
        if (m_render_config.m_draw_sphere_solid)
        {
            Scene3D_ObjectBuilder builder = m_pseudo_scene.CreateObjectBuilder();
            builder.RenderModel_SetExisting(std::make_unique<SphereModel>(radius, PUtil::ToGlm(trans.getOrigin()), PUtil::ToGlm(trans.getRotation()), PUtil::ToGlm(color)));
            m_pseudo_scene.AddObjectFromBuilder(std::move(builder));
        }
        else 
        {
            btIDebugDraw::drawSphere(radius, trans, color);
        }
    }

    void BulletDebugDraw_RenderPipeline::drawSphere(const btVector3& p, float radius, const btVector3& color) noexcept
    {
        if (m_render_config.m_draw_sphere_solid)
        {
            Scene3D_ObjectBuilder builder = m_pseudo_scene.CreateObjectBuilder();
            builder.RenderModel_SetExisting(std::make_unique<SphereModel>(radius, PUtil::ToGlm(p), glm::identity<glm::quat>(), PUtil::ToGlm(color)));
            m_pseudo_scene.AddObjectFromBuilder(std::move(builder));
        }
        else 
        {
            btIDebugDraw::drawSphere(p, radius, color);
        }
    }

    void BulletDebugDraw_RenderPipeline::drawTriangle(const btVector3& v0, const btVector3& v1, const btVector3& v2, const btVector3& n0, const btVector3& n1, const btVector3& n2, const btVector3& color, float alpha) noexcept
    {
        std::vector<Vertex> vertices;
        vertices.reserve(3);
        vertices[0] = Vertex { PUtil::ToGlm(v0), PUtil::ToGlm(n0), {0, 0}};
        vertices[0] = Vertex { PUtil::ToGlm(v1), PUtil::ToGlm(n1), {0, 1}};
        vertices[0] = Vertex { PUtil::ToGlm(v2), PUtil::ToGlm(n2), {1, 0}};

        std::vector<GLuint> indices;
        indices.reserve(3);
        indices[0] = 0;
        indices[1] = 1;
        indices[2] = 2;

        MaterialPBR material {.m_base_color_factor = PUtil::ToGlm(color) };
        m_triangle_mesh_data_in_flight.emplace_back(std::move(vertices), std::move(indices), std::make_shared<MaterialPBR>(material));
    }   

    void BulletDebugDraw_RenderPipeline::drawTriangle(const btVector3& v0, const btVector3& v1, const btVector3& v2, const btVector3& color, float alpha) noexcept
    {
        const glm::vec3 p0 = PUtil::ToGlm(v0);
        const glm::vec3 p1 = PUtil::ToGlm(v1);
        const glm::vec3 p2 = PUtil::ToGlm(v2);

        const glm::vec3 normal = glm::normalize(glm::cross(p1 - p0, p2 - p0));

        std::vector<Vertex> vertices;
        vertices.reserve(3);
        vertices[0] = Vertex { PUtil::ToGlm(v0), normal, {0, 0}};
        vertices[0] = Vertex { PUtil::ToGlm(v1), normal, {0, 1}};
        vertices[0] = Vertex { PUtil::ToGlm(v2), normal, {1, 0}};

        std::vector<GLuint> indices;
        indices.reserve(3);
        indices[0] = 0;
        indices[1] = 1;
        indices[2] = 2;

        MaterialPBR material {.m_base_color_factor = PUtil::ToGlm(color) };
        m_triangle_mesh_data_in_flight.emplace_back(std::move(vertices), std::move(indices), std::make_shared<MaterialPBR>(material));
    }

    void BulletDebugDraw_RenderPipeline::drawContactPoint(const btVector3& PointOnB, const btVector3& normalOnB, float distance, int lifeTime, const btVector3& color) noexcept
    {
        m_draw_points_pipeline.EmplaceBackPoint(PUtil::ToGlm(PointOnB), PUtil::ToGlm(color));
    }

    void BulletDebugDraw_RenderPipeline::reportErrorWarning(const char* warning_string) noexcept
    {
        (void)warning_string;
    }

    void BulletDebugDraw_RenderPipeline::draw3dText(const btVector3& location, const char* text_string) noexcept
    {
        (void)location; (void)text_string;
    }

    void BulletDebugDraw_RenderPipeline::setDebugMode(int debug_mode) noexcept
    {
        m_render_config.m_debug_mode = debug_mode;
    }

    int  BulletDebugDraw_RenderPipeline::getDebugMode() const noexcept
    {
        return m_render_config.m_debug_mode;
    }

    void BulletDebugDraw_RenderPipeline::drawAabb(const btVector3& from, const btVector3& to, const btVector3& color) noexcept
    {
        btIDebugDraw::drawAabb(from, to, color);
    }

    void BulletDebugDraw_RenderPipeline::drawTransform(const btTransform& transform, float ortho_len) noexcept
    {
        btIDebugDraw::drawTransform(transform, ortho_len);
    }

    void BulletDebugDraw_RenderPipeline::drawArc(const btVector3& center, const btVector3& normal, const btVector3& axis, float radiusA, float radiusB, float minAngle, float maxAngle,
                                                 const btVector3& color, bool drawSect, float step_degrees) noexcept
    {
        btIDebugDraw::drawArc(center, normal, axis, radiusA, radiusB, minAngle, maxAngle, color, drawSect);
    }

    void BulletDebugDraw_RenderPipeline::drawSpherePatch(const btVector3& center, const btVector3& up, const btVector3& axis, float radius,
                                    float minTh, float maxTh, float minPs, float maxPs, const btVector3& color, float step_degrees, bool draw_center) noexcept
    {
        btIDebugDraw::drawSpherePatch(center, up, axis, radius, minTh, maxTh, minPs, maxPs, color, step_degrees, draw_center);
    }

    void BulletDebugDraw_RenderPipeline::drawBox(const btVector3& bbMin, const btVector3& bbMax, const btVector3& color) noexcept
    {
        if (m_render_config.m_draw_box_solid)
        {
            const btVector3 bt_half_extents = (bbMax - bbMin) * btScalar(0.5);
            const btVector3 bt_center      = (bbMax + bbMin) * btScalar(0.5);

            const glm::vec3 half_extents = PUtil::ToGlm(bt_half_extents);
            const glm::vec3 center      = PUtil::ToGlm(bt_center);
            const glm::vec3 boxColor    = PUtil::ToGlm(color);

            Scene3D_ObjectBuilder builder = m_pseudo_scene.CreateObjectBuilder();
            builder.RenderModel_SetExisting(std::make_unique<BoxModel>(half_extents, center, glm::identity<glm::quat>(), boxColor));
            m_pseudo_scene.AddObjectFromBuilder(std::move(builder));
        }
        else
        {
            btIDebugDraw::drawBox(bbMin, bbMax, color);
        }
    }

    void BulletDebugDraw_RenderPipeline::drawBox(const btVector3& bbMin, const btVector3& bbMax, const btTransform& trans, const btVector3& color) noexcept
    {
        if (m_render_config.m_draw_box_solid)
        {
            const btVector3 bt_half_extents = (bbMax - bbMin) * btScalar(0.5);

            const glm::vec3 half_extents = PUtil::ToGlm(bt_half_extents);
            const glm::vec3 position     = PUtil::ToGlm(trans.getOrigin());
            const glm::quat rotation     = PUtil::ToGlm(trans.getRotation());
            const glm::vec3 box_color    = PUtil::ToGlm(color);

            Scene3D_ObjectBuilder builder = m_pseudo_scene.CreateObjectBuilder();
            builder.RenderModel_SetExisting(std::make_unique<BoxModel>(half_extents, position, rotation, box_color));
            m_pseudo_scene.AddObjectFromBuilder(std::move(builder));
        }
        else
        {
            btIDebugDraw::drawBox(bbMin, bbMax, trans, color);
        }
    }

    void BulletDebugDraw_RenderPipeline::drawCapsule(float radius, float half_height, int up_axis, const btTransform& transform, const btVector3& color) noexcept
    {
        if (m_render_config.m_draw_capsule_solid)
        {
            Scene3D_ObjectBuilder builder = m_pseudo_scene.CreateObjectBuilder();
            builder.RenderModel_SetExisting(std::make_unique<CapsuleModel>(radius, half_height * 2, up_axis, PUtil::ToGlm(transform.getOrigin()), PUtil::ToGlm(transform.getRotation()), PUtil::ToGlm(color)));
            m_pseudo_scene.AddObjectFromBuilder(std::move(builder));
        }
        else
        {
            btIDebugDraw::drawCapsule(radius, half_height, up_axis, transform, color);
        }
    }

    void BulletDebugDraw_RenderPipeline::drawCylinder(float radius, float half_height, int up_axis, const btTransform& transform, const btVector3& color) noexcept
    {
        if (m_render_config.m_draw_cylinder_solid)
        {
            Scene3D_ObjectBuilder builder = m_pseudo_scene.CreateObjectBuilder();
            builder.RenderModel_SetExisting(std::make_unique<CylinderModel>(radius, half_height * 2, up_axis, PUtil::ToGlm(transform.getOrigin()), PUtil::ToGlm(transform.getRotation()), PUtil::ToGlm(color)));
            m_pseudo_scene.AddObjectFromBuilder(std::move(builder));
        }
        else
        {
            btIDebugDraw::drawCylinder(radius, half_height, up_axis, transform, color);
        }
    }

    void BulletDebugDraw_RenderPipeline::drawCone(float radius, float height, int upAxis, const btTransform& transform, const btVector3& color) noexcept
    {
        btIDebugDraw::drawCone(radius, height, upAxis, transform, color);
    }

    void BulletDebugDraw_RenderPipeline::drawPlane(const btVector3& plane_normal, float plane_const, const btTransform& transform, const btVector3& color) noexcept
    {
        btIDebugDraw::drawPlane(plane_normal, plane_const, transform, color);
    }

    void BulletDebugDraw_RenderPipeline::clearLines() noexcept
    {   
        
    }

    void BulletDebugDraw_RenderPipeline::flushLines() noexcept
    {

    }

    void BulletDebugDraw_RenderPipeline::SetCameraData(const glm::mat4& cam_matrix, const glm::vec3& position) noexcept
    {
        m_draw_lines_pipeline.SetCameraData(cam_matrix);
        m_draw_points_pipeline.SetCameraMatrix(cam_matrix);
        m_indirect_3d_pipeline.SetCameraData(cam_matrix, position);
        m_static_indirect_pipeline.SetCameraData(cam_matrix, position);
    }
    
    void BulletDebugDraw_RenderPipeline::ClearAllData() noexcept
    {
        m_static_indirect_pipeline.SetSceneData({}, m_pseudo_scene.GetLightVectorConstRef());
        ClearNonStaticData();
    }

    void BulletDebugDraw_RenderPipeline::ClearNonStaticData() noexcept
    {        
        m_draw_lines_pipeline.ClearAllLines();
        m_draw_points_pipeline.ClearAllPoints();
        m_indirect_3d_pipeline.SetSceneData({}, m_pseudo_scene.GetLightVectorConstRef());
        m_pseudo_scene.ClearAllSceneObjects();
    }

    void BulletDebugDraw_RenderPipeline::AddCompletedStaticMeshes(const std::vector<CompletedStaticMesh>& meshes) noexcept
    {
        for (const auto& m : meshes)
        {
            std::vector<Vertex> vertices;
            vertices.reserve(m.m_vertices.size());
            std::vector<GLuint> indices;
            indices.reserve(m.m_vertices.size());

            for (size_t i = 0; i < m.m_vertices.size(); ++i)
            {
                vertices.push_back(m.m_vertices[i]);
                indices.push_back(static_cast<GLuint>(i));
            }

            MaterialPBR material{ .m_base_color_factor = m.m_color };

            Scene3D_ObjectBuilder builder = m_static_scene.CreateObjectBuilder();

            std::vector<Mesh> mesh_vec { Mesh{std::move(vertices), std::move(indices), std::make_shared<MaterialPBR>(material)} };
            const glm::vec3 position {0};
            const glm::quat rotation = glm::identity<glm::quat>();

            builder.RenderModel_SetExisting(std::make_unique<PointsModel>(std::move(mesh_vec), position, rotation, m.m_color));
            m_static_scene.AddObjectFromBuilder(std::move(builder));
        }
    }

    void BulletDebugDraw_RenderPipeline::Render() noexcept
    {
        if (! m_triangle_mesh_data_in_flight.empty())
        {
            Scene3D_ObjectBuilder builder = m_pseudo_scene.CreateObjectBuilder();
            const glm::vec3 pos {0};
            const glm::quat rot = glm::identity<glm::quat>();
            const glm::vec3 pseudo_color {1.0f};
            builder.RenderModel_SetExisting(std::make_unique<PointsModel>(std::move(m_triangle_mesh_data_in_flight), pos, rot, pseudo_color));
            m_pseudo_scene.AddObjectFromBuilder(std::move(builder));
            m_triangle_mesh_data_in_flight.clear();
        }

        if (m_pseudo_scene.GetAndResetObjectVecChangeFlag())
        {
            m_indirect_3d_pipeline.SetSceneData(m_pseudo_scene.GetRenderModelVector(), m_pseudo_scene.GetLightVectorConstRef());
        }
        else 
        {
            m_indirect_3d_pipeline.UpdateModelTransforms(m_pseudo_scene.GetRenderModelVector(), m_indirect_3d_pipeline.GetCameraRenderData().m_cam_matrix);
        }

        if (m_static_scene.GetAndResetObjectVecChangeFlag())
        {
            m_static_indirect_pipeline.SetSceneData(m_static_scene.GetRenderModelVector(), m_static_scene.GetLightVectorConstRef());
        }

        m_static_indirect_pipeline.GetRenderConfigRef() = m_render_config.m_indirect_render_config;
        m_static_indirect_pipeline.Render();

        m_indirect_3d_pipeline.GetRenderConfigRef() = m_render_config.m_indirect_render_config;
        m_indirect_3d_pipeline.Render();

        m_render_config.m_use_depth_test_for_non_solid ? glEnable(GL_DEPTH_TEST) : glDisable(GL_DEPTH_TEST);
        m_draw_points_pipeline.Render();
        m_draw_lines_pipeline.Render();
        glEnable(GL_DEPTH_TEST);
    }
}