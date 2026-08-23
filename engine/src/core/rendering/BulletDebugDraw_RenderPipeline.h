#pragma once

//Bullet
#include <btBulletDynamicsCommon.h>

//own
#include "core/model/Mesh.h"
#include "core/model/PointsModel.h"
#include "core/rendering/DrawLines3D_RenderPipeline.h"
#include "core/rendering/DrawPoints3D_RenderPipeline.h"
#include "core/rendering/IndirectDraw3D_RenderPipeline.h"
#include "core/scene/Scene3D.h"

namespace CoreEngine
{
    class BulletDebugDraw_RenderPipeline : public btIDebugDraw
    {
    public:
        struct CompletedStaticMesh
        {
            uint64_t m_mesh_id;
            glm::vec3 m_color;
            std::vector<Vertex> m_vertices;
        };

        struct RenderConfig
        {
            RenderConfig() noexcept
            {
                m_indirect_render_config.m_use_cull_face = false;
                m_indirect_render_config.m_frustum_cull  = false;
            };

            int  m_debug_mode = btIDebugDraw::DBG_DrawContactPoints | btIDebugDraw::DBG_DrawFrames;
            bool m_use_depth_test_for_non_solid = true;
            bool m_draw_sphere_solid   = false;
            bool m_draw_box_solid      = false;
            bool m_draw_capsule_solid  = false;
            bool m_draw_cylinder_solid = false;
            IndirectDraw3D_RenderPipeline::RenderConfig m_indirect_render_config {};
        };
        BulletDebugDraw_RenderPipeline() noexcept;

        virtual void drawLine(const btVector3& from, const btVector3& to, const btVector3& color) noexcept override;
        virtual void drawLine(const btVector3& from, const btVector3& to, const btVector3& fromColor, const btVector3& toColor) noexcept override;
        virtual void drawSphere(float radius, const btTransform& transform, const btVector3& color) noexcept override;
        virtual void drawSphere(const btVector3& p, float radius, const btVector3& color) noexcept override;
        virtual void drawTriangle(const btVector3& v0, const btVector3& v1, const btVector3& v2, const btVector3& n0, const btVector3& n1, const btVector3& n2, const btVector3& color, float alpha) noexcept override;
        virtual void drawTriangle(const btVector3& v0, const btVector3& v1, const btVector3& v2, const btVector3& color, float alpha) noexcept override;
        virtual void drawContactPoint(const btVector3& PointOnB, const btVector3& normalOnB, float distance, int lifeTime, const btVector3& color) noexcept override;
        virtual void reportErrorWarning(const char* warningString) noexcept override;
        virtual void draw3dText(const btVector3& location, const char* textString) noexcept override;
        virtual void setDebugMode(int debugMode) noexcept override;
        virtual int  getDebugMode() const noexcept override;
        virtual void drawAabb(const btVector3& from, const btVector3& to, const btVector3& color) noexcept override;
        virtual void drawTransform(const btTransform& transform, float orthoLen) noexcept override;
        virtual void drawArc(const btVector3& center, const btVector3& normal, const btVector3& axis, float radiusA, float radiusB, float minAngle, float maxAngle,
                            const btVector3& color, bool drawSect, float stepDegrees = float(10.f)) noexcept override;
        virtual void drawSpherePatch(const btVector3& center, const btVector3& up, const btVector3& axis, float radius,
                                    float minTh, float maxTh, float minPs, float maxPs, const btVector3& color, float stepDegrees = float(10.f), bool drawCenter = true) noexcept override;
        virtual void drawBox(const btVector3& bbMin, const btVector3& bbMax, const btVector3& color) noexcept override;
        virtual void drawBox(const btVector3& bbMin, const btVector3& bbMax, const btTransform& trans, const btVector3& color) noexcept override;
        virtual void drawCapsule(float radius, float halfHeight, int upAxis, const btTransform& transform, const btVector3& color) noexcept override;
        virtual void drawCylinder(float radius, float halfHeight, int upAxis, const btTransform& transform, const btVector3& color) noexcept override;
        virtual void drawCone(float radius, float height, int upAxis, const btTransform& transform, const btVector3& color) noexcept override;
        virtual void drawPlane(const btVector3& planeNormal, float planeConst, const btTransform& transform, const btVector3& color) noexcept override;
        virtual void clearLines() noexcept override;
        virtual void flushLines() noexcept override;

        void SetRenderconfig(RenderConfig config) noexcept { m_render_config = config; }
        [[nodiscard]] RenderConfig GetRenderConfig() const noexcept { return m_render_config; }
        void SetCameraData(const glm::mat4& cam_matrix, const glm::vec3& position) noexcept;
        void AddCompletedStaticMeshes(const std::vector<CompletedStaticMesh>& meshes) noexcept;

        void ClearAllData() noexcept;
        void ClearNonStaticData() noexcept;
        void Render() noexcept;

    private:
        std::vector<Mesh> m_triangle_mesh_data_in_flight;
        DrawLines3D_RenderPipeline  m_draw_lines_pipeline;
        DrawPoints3D_RenderPipeline m_draw_points_pipeline;
        IndirectDraw3D_RenderPipeline m_indirect_3d_pipeline;
        Scene3D m_pseudo_scene;
        RenderConfig m_render_config;

        IndirectDraw3D_RenderPipeline m_static_indirect_pipeline;
        Scene3D m_static_scene;
    };

}