#include "Tilc/Game3D/Light.h"
#include "Tilc/Game3D/Mesh.h"
#include "Tilc/Game3D/Camera.h"
#include "Tilc/Utils/Math.h"

void Tilc::Game3D::TDirectionalLight::SendLightParametersToPipelineOfTheMesh(TMesh* Mesh, int LightIndex)
{
	std::string LightGLSLVar = "DirectionalLights[" + std::to_string(LightIndex) + "]";

	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".Direction");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightComponents.Ambient");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightComponents.Diffuse");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightComponents.Specular");

	Mesh->m_Pipeline->SetVec3(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".Direction", Tilc::TVector3D<float>(-0.2f, -1.0f, -0.3f));
	Mesh->m_Pipeline->SetVec3(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightComponents.Ambient", m_AmbientColor);
	Mesh->m_Pipeline->SetVec3(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightComponents.Diffuse", m_DiffuseColor);
	Mesh->m_Pipeline->SetVec3(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightComponents.Specular", m_SpecularColor);
}

void Tilc::Game3D::TPointLight::SendLightParametersToPipelineOfTheMesh(TMesh* Mesh, int LightIndex)
{
	std::string LightGLSLVar = "PointLights[" + std::to_string(LightIndex) + "]";

	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".Position");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightComponents.Ambient");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightComponents.Diffuse");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightComponents.Specular");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".ConstantAttenuationFactor");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LinearAttenuationFactor");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".QuadraticAttenuationFactor");

	Mesh->m_Pipeline->SetVec3(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".Position", m_Position);
	Mesh->m_Pipeline->SetVec3(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightComponents.Ambient", m_AmbientColor);
	Mesh->m_Pipeline->SetVec3(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightComponents.Diffuse", m_DiffuseColor);
	Mesh->m_Pipeline->SetVec3(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightComponents.Specular", m_SpecularColor);
	Mesh->m_Pipeline->SetFloat(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".ConstantAttenuationFactor", m_ConstantAttenuationFactor);
	Mesh->m_Pipeline->SetFloat(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LinearAttenuationFactor", m_LinearAttenuationFactor);
	Mesh->m_Pipeline->SetFloat(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".QuadraticAttenuationFactor", m_QuadraticAttenuationFactor);
}

void Tilc::Game3D::TSpotLight::SendLightParametersToPipelineOfTheMesh(TMesh* Mesh, int LightIndex)
{
	std::string LightGLSLVar = "SpotLights[" + std::to_string(LightIndex) + "]";

	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".Direction");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".CosineInnerConeAngle");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".CosineOuterConeAngle");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightProperties.Position");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightProperties.LightComponents.Ambient");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightProperties.LightComponents.Diffuse");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightProperties.LightComponents.Specular");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightProperties.ConstantAttenuationFactor");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightProperties.LinearAttenuationFactor");
	Mesh->m_Pipeline->AddUniform(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightProperties.QuadraticAttenuationFactor");

	Mesh->m_Pipeline->SetVec3(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".Direction", m_Direction);
	Mesh->m_Pipeline->SetFloat(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".CosineInnerConeAngle", glm::cos(DEG_TO_RAD(12.5f)));
	Mesh->m_Pipeline->SetFloat(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".CosineOuterConeAngle", glm::cos(DEG_TO_RAD(17.5f)));
	Mesh->m_Pipeline->SetVec3(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightProperties.Position", m_Position);
	Mesh->m_Pipeline->SetVec3(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightProperties.LightComponents.Ambient", m_AmbientColor);
	Mesh->m_Pipeline->SetVec3(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightProperties.LightComponents.Diffuse", m_DiffuseColor);
	Mesh->m_Pipeline->SetVec3(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightProperties.LightComponents.Specular", m_SpecularColor);
	Mesh->m_Pipeline->SetFloat(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightProperties.ConstantAttenuationFactor", m_ConstantAttenuationFactor);
	Mesh->m_Pipeline->SetFloat(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightProperties.LinearAttenuationFactor", m_LinearAttenuationFactor);
	Mesh->m_Pipeline->SetFloat(Mesh->m_Pipeline->m_FragmentShader, LightGLSLVar + ".LightProperties.QuadraticAttenuationFactor", m_QuadraticAttenuationFactor);
}
