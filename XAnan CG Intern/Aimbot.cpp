#include "Aimbot.h"
#include <cmath>
#include <Windows.h>

Vector3 LastAngles{};
bool ShotFired = false;
Vector3 WantAngle{};

bool Aimbot::GetBestTarget()
{
	Target::addr = 0; // Reset poprzedniego celu przed szukaniem nowego

	Player LocalPlayer{};
	LocalPlayer.control = Address::GetLocalPlayerControl();
	if (!LocalPlayer.control)
		return false;

	LocalPlayer.pawn = Get::PlayerPawnAddress(LocalPlayer.control);
	if (!LocalPlayer.pawn)
		return false;

	LocalPlayer.team = Get::PlayerTeam(LocalPlayer.pawn);
	if (!Get::PlayerAlive(LocalPlayer.pawn))
		return false;

	float LastDistance = 999999999.0f;
	Vector3 Window = Get::WindowSize();

	for (int i = 0; i < 64; ++i)
	{
		Player Entity{};
		Entity.control = Address::GetEntityBase(i);
		if (!Entity.control)
			continue;

		if (!Get::PawnAlive(Entity.control))
			continue;

		Entity.pawn = Get::PlayerPawnAddress(Entity.control);
		if (!Entity.pawn || Entity.pawn == LocalPlayer.pawn)
			continue;

		Entity.team = Get::PlayerTeam(Entity.pawn);
		Entity.health = Get::PlayerHealth(Entity.pawn);

		if (Get::IsDormant(Entity.pawn))
			continue;

		if (Menu::TeamCheck && Entity.team == LocalPlayer.team)
			continue;

		if (Entity.team != 2 && Entity.team != 3)
			continue;

		if (!Get::PlayerAlive(Entity.pawn))
			continue;

		Vector3 AimPos = Get::BonePos(Entity.pawn, Menu::Aimbot::AimPos);
		Vector3 EndPos{};

		if (!Utils::WorldToScreen(AimPos, EndPos, Address::GetViewMatrixPtr(), Window.x, Window.y))
			continue;

		float centerX = Window.x / 2.0f;
		float centerY = Window.y / 2.0f;

		if (EndPos.x > centerX - Menu::Aimbot::AimSize && EndPos.x < centerX + Menu::Aimbot::AimSize &&
			EndPos.y > centerY - Menu::Aimbot::AimSize && EndPos.y < centerY + Menu::Aimbot::AimSize)
		{
			float left = centerX - EndPos.x;
			float right = centerY - EndPos.y;
			float Distance = Math::distance(left, right);

			if (Distance < LastDistance)
			{
				LastDistance = Distance;
				Target::addr = Entity.pawn;
			}
		}
	}

	return Target::addr != 0; // Zwraca true tylko wtedy, gdy faktycznie znaleziono cel
}

void Aimbot::NormalizePitch(float& pPitch)
{
	if (pPitch < -89.0f) pPitch = -89.0f;
	if (pPitch > 89.0f) pPitch = 89.0f;
}

void Aimbot::NormalizeYaw(float& pYaw)
{
	while (pYaw > 180.f) pYaw -= 360.f;
	while (pYaw < -180.f) pYaw += 360.f;
}

float Aimbot::GetMagnitude(const Vector3& pVec)
{
	return std::sqrtf((pVec.x * pVec.x) + (pVec.y * pVec.y) + (pVec.z * pVec.z));
}

Vector3 Aimbot::GetTargetAngle(Vector3 pTargetPos)
{
	Vector3 targetAngle{};
	Player LocalPlayer{};

	LocalPlayer.control = Address::GetLocalPlayerControl();
	if (!LocalPlayer.control) return targetAngle;

	LocalPlayer.pawn = Get::PlayerPawnAddress(LocalPlayer.control);
	if (!LocalPlayer.pawn) return targetAngle;

	Vector3 lpPos = Get::LastCameraPos(LocalPlayer.pawn);
	const Vector3 deltaPos{ pTargetPos - lpPos };
	const float distPos{ GetMagnitude(deltaPos) };

	if (distPos == 0.0f) return targetAngle; // Ochrona przed dzieleniem przez zero

	constexpr float radToDegree{ 57.2957795f };
	targetAngle.x = -asinf(deltaPos.z / distPos) * radToDegree;
	targetAngle.y = atan2f(deltaPos.y, deltaPos.x) * radToDegree;
	targetAngle.z = 0.0f;

	NormalizePitch(targetAngle.x);
	NormalizeYaw(targetAngle.y);

	return targetAngle;
}

void Aimbot::ReleaseMouseButton()
{
	std::this_thread::sleep_for(std::chrono::milliseconds(200));
	mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
}

bool Aimbot::ShotTarget()
{
	if (!Target::addr) return false;

	LastAngles = LocalPlayer::GetViewAngles();
	Vector3 targetAngle = Aimbot::GetTargetAngle(Get::BonePos(Target::addr, Menu::Aimbot::AimPos));
	LocalPlayer::SetViewAngles(targetAngle);
	
	ShotFired = true;
	return true;
}

bool Aimbot::Start()
{
	if (GetAsyncKeyState(Menu::Aimbot::AimKey) & 0x8000)
	{
		if (GetBestTarget() && Get::PlayerAlive(Target::addr))
		{
			ShotTarget();
		}
		else
		{
			Target::addr = 0;
		}
	}
	else
	{
		Target::addr = 0;
	}

	if (ShotFired)
	{
		ShotFired = false;
	}

	return true;
}
