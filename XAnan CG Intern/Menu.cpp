#include "menu.h"
#include <string>
#include <cstdio>
#include <cctype>
#include <cmath>

namespace
{
	char g_configName[64] = "default";
	char g_configStatus[128] = "Choose a name, then save or load a profile.";

	std::string ConfigFilePath()
	{
		CreateDirectoryA("PurpleWIN", nullptr);
		CreateDirectoryA("PurpleWIN\\configs", nullptr);
		return std::string("PurpleWIN\\configs\\") + g_configName + ".ini";
	}
	bool ValidConfigName()
	{
		if (g_configName[0] == '\0') return false;
		for (const unsigned char ch : std::string(g_configName))
			if (!std::isalnum(ch) && ch != '_' && ch != '-') return false;
		return true;
	}
	void WriteConfigValue(const std::string& path, const char* key, int value)
	{
		char buffer[24]{};
		std::snprintf(buffer, sizeof(buffer), "%d", value);
		WritePrivateProfileStringA("PurpleWIN", key, buffer, path.c_str());
	}
	int ReadConfigValue(const std::string& path, const char* key, int fallback)
	{
		return static_cast<int>(GetPrivateProfileIntA("PurpleWIN", key, fallback, path.c_str()));
	}
	void SavePurpleConfig()
	{
		if (!ValidConfigName()) { strcpy_s(g_configStatus, "Invalid name. Use letters, numbers, _ or -."); return; }
		const std::string path = ConfigFilePath();
		WriteConfigValue(path, "bESP", Menu::bESP);
		WriteConfigValue(path, "bAimBot", Menu::bAimBot);
		WriteConfigValue(path, "AimKey", Menu::Aimbot::AimKey);
		WriteConfigValue(path, "Client", Menu::Aimbot::Client);
		WriteConfigValue(path, "TeamCheck", Menu::Aimbot::TeamCheck);
		WriteConfigValue(path, "AimSize", Menu::Aimbot::AimSize);
		WriteConfigValue(path, "AimPos", Menu::Aimbot::AimPos);
		WriteConfigValue(path, "Box", Menu::ESP::Box);
		WriteConfigValue(path, "BoxType", Menu::ESP::BoxType);
		WriteConfigValue(path, "Health", Menu::ESP::Health);
		WriteConfigValue(path, "Name", Menu::ESP::Name);
		WriteConfigValue(path, "Weapon", Menu::ESP::Weapon);
		WriteConfigValue(path, "Line", Menu::ESP::Line);
		WriteConfigValue(path, "LineType", Menu::ESP::LineType);
		WriteConfigValue(path, "AimCricle", Menu::ESP::AimCricle);
		WriteConfigValue(path, "CricleType", Menu::ESP::CricleType);
		WriteConfigValue(path, "Bone", Menu::ESP::Bone);
		WriteConfigValue(path, "HeadCricle", Menu::ESP::HeadCricle);
		WriteConfigValue(path, "Glow", Menu::ESP::Glow);
		WriteConfigValue(path, "Rander", Menu::Misc::Rander);
		strcpy_s(g_configStatus, "Profile saved successfully.");
	}
	void LoadPurpleConfig()
	{
		if (!ValidConfigName()) { strcpy_s(g_configStatus, "Invalid name. Use letters, numbers, _ or -."); return; }
		const std::string path = ConfigFilePath();
		Menu::bESP = ReadConfigValue(path, "bESP", Menu::bESP) != 0;
		Menu::bAimBot = ReadConfigValue(path, "bAimBot", Menu::bAimBot) != 0;
		Menu::Aimbot::AimKey = ReadConfigValue(path, "AimKey", Menu::Aimbot::AimKey);
		Menu::Aimbot::Client = ReadConfigValue(path, "Client", Menu::Aimbot::Client) != 0;
		Menu::Aimbot::TeamCheck = ReadConfigValue(path, "TeamCheck", Menu::Aimbot::TeamCheck) != 0;
		Menu::Aimbot::AimSize = ReadConfigValue(path, "AimSize", Menu::Aimbot::AimSize);
		Menu::Aimbot::AimPos = ReadConfigValue(path, "AimPos", Menu::Aimbot::AimPos);
		Menu::ESP::Box = ReadConfigValue(path, "Box", Menu::ESP::Box) != 0;
		Menu::ESP::BoxType = ReadConfigValue(path, "BoxType", Menu::ESP::BoxType);
		Menu::ESP::Health = ReadConfigValue(path, "Health", Menu::ESP::Health) != 0;
		Menu::ESP::Name = ReadConfigValue(path, "Name", Menu::ESP::Name) != 0;
		Menu::ESP::Weapon = ReadConfigValue(path, "Weapon", Menu::ESP::Weapon) != 0;
		Menu::ESP::Line = ReadConfigValue(path, "Line", Menu::ESP::Line) != 0;
		Menu::ESP::LineType = ReadConfigValue(path, "LineType", Menu::ESP::LineType);
		Menu::ESP::AimCricle = ReadConfigValue(path, "AimCricle", Menu::ESP::AimCricle) != 0;
		Menu::ESP::CricleType = ReadConfigValue(path, "CricleType", Menu::ESP::CricleType);
		Menu::ESP::Bone = ReadConfigValue(path, "Bone", Menu::ESP::Bone) != 0;
		Menu::ESP::HeadCricle = ReadConfigValue(path, "HeadCricle", Menu::ESP::HeadCricle) != 0;
		Menu::ESP::Glow = ReadConfigValue(path, "Glow", Menu::ESP::Glow) != 0;
		Menu::Misc::Rander = ReadConfigValue(path, "Rander", Menu::Misc::Rander) != 0;
		strcpy_s(g_configStatus, "Profile loaded successfully.");
	}
}



void Menu::start() 
{

	ImGui::SetNextWindowSize(ImVec2(855 * dpi_scale, 790 * dpi_scale));
	ImGui::Begin("Menu", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoBackground);
	{
		ImGuiStyle& s = ImGui::GetStyle();

		s.Colors[ImGuiCol_WindowBg] = ImColor(13, 14, 21, 255);
		s.Colors[ImGuiCol_ChildBg] = ImColor(20, 21, 31, 255);
		s.Colors[ImGuiCol_PopupBg] = ImColor(24, 24, 36, 255);
		s.Colors[ImGuiCol_Text] = ImColor(222, 220, 237, 255);
		s.Colors[ImGuiCol_TextDisabled] = ImColor(132, 132, 153, 255);
		s.Colors[ImGuiCol_Border] = ImColor(47, 44, 66, 255);
		s.Colors[ImGuiCol_TextSelectedBg] = ImColor(151, 105, 255, 100);
		s.Colors[ImGuiCol_FrameBg] = ImColor(25, 26, 39, 255);
		s.Colors[ImGuiCol_FrameBgHovered] = ImColor(39, 36, 57, 255);
		s.Colors[ImGuiCol_FrameBgActive] = ImColor(49, 42, 72, 255);
		s.Colors[ImGuiCol_CheckMark] = ImColor(244, 238, 255, 255);
		s.Colors[ImGuiCol_SliderGrab] = ImColor(151, 105, 255, 255);
		s.Colors[ImGuiCol_SliderGrabActive] = ImColor(184, 153, 255, 255);
		s.Colors[ImGuiCol_Button] = ImColor(38, 33, 55, 255);
		s.Colors[ImGuiCol_ButtonHovered] = ImColor(58, 46, 86, 255);
		s.Colors[ImGuiCol_ButtonActive] = ImColor(79, 57, 117, 255);


		s.Colors[ImGuiCol_ScrollbarGrab] = ImColor(75, 62, 111, 255);
		s.Colors[ImGuiCol_ScrollbarGrabHovered] = ImColor(111, 86, 164, 255);
		s.Colors[ImGuiCol_ScrollbarGrabActive] = ImColor(151, 105, 255, 255);

		s.WindowBorderSize = 0;
		s.WindowPadding = ImVec2(0, 0);
		s.WindowRounding = 12.f;
		s.PopupBorderSize = 0.f;
		s.PopupRounding = 9.f;
		s.ChildRounding = 10;
		s.ChildBorderSize = 1.f;
		s.FrameBorderSize = 0.0f;
		s.ScrollbarSize = 3.0f;
		s.FrameRounding = 7.f;
		s.ItemSpacing = ImVec2(0, 15);
		s.ItemInnerSpacing = ImVec2(10, 0);

		const auto& p = ImGui::GetWindowPos();


		ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
		ImGui::BeginChild("G-Tab", ImVec2(173 * dpi_scale, 790 * dpi_scale), false);
		{
			ImGui::GetForegroundDrawList()->AddText(tab_text3, 35 * dpi_scale, ImVec2(16 * dpi_scale + p.x, 12 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "PurpleWIN");
			ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(0 + p.x, 0 + p.y), ImVec2(273 * dpi_scale + p.x, 790 * dpi_scale + p.y), ImGui::GetColorU32(colors::Tab_Child), s.WindowRounding);

			ImGui::SetCursorPosY(60);

			ImGui::SetWindowFontScale(dpi_scale);
			if (ImGui::Tab("H", "Legitbot", "Aim settings", 0 == Gui::tabs, ImVec2(150 * dpi_scale, 42 * dpi_scale))) Gui::tabs = 0;
			if (ImGui::Tab("G", "Changer", "Inventory and profile", 1 == Gui::tabs, ImVec2(150 * dpi_scale, 42 * dpi_scale)))Gui::tabs = 1;
			if (ImGui::Tab("F", "ESP", "Player overlay settings", 2 == Gui::tabs, ImVec2(150 * dpi_scale, 42 * dpi_scale))) Gui::tabs = 2;
			if (ImGui::Tab("E", "Misc", "Other options", 3 == Gui::tabs, ImVec2(150 * dpi_scale, 42 * dpi_scale))) Gui::tabs = 3;
			if (ImGui::Tab("B", "Configs", "Save and load settings", 4 == Gui::tabs, ImVec2(150 * dpi_scale, 42 * dpi_scale))) Gui::tabs = 4;

		}ImGui::EndChild();


		ImGui::PopStyleColor();

		ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(0 + p.x, 0 + p.y), ImVec2(855 * dpi_scale + p.x, 790 * dpi_scale + p.y), ImGui::GetColorU32(colors::main_color), s.WindowRounding);
		// Soft animated PurpleWIN ambience: moving glow, drifting particles and a live status pulse.
		{
			ImDrawList* draw = ImGui::GetWindowDrawList();
			const float t = static_cast<float>(ImGui::GetTime());
			const float pulse = 0.5f + 0.5f * std::sin(t * 1.8f);
			const ImU32 glowA = IM_COL32(122, 76, 220, static_cast<int>(18 + pulse * 18));
			const ImU32 glowB = IM_COL32(75, 55, 145, 0);

			draw->AddRectFilledMultiColor(
				ImVec2(p.x + 173 * dpi_scale, p.y),
				ImVec2(p.x + 855 * dpi_scale, p.y + 7 * dpi_scale),
				IM_COL32(112, 78, 210, 230), IM_COL32(177, 130, 255, 190),
				IM_COL32(70, 53, 130, 0), IM_COL32(112, 78, 210, 0));

			const float glowX = p.x + (260.f + 500.f * (0.5f + 0.5f * std::sin(t * 0.32f))) * dpi_scale;
			draw->AddCircleFilled(ImVec2(glowX, p.y + 4 * dpi_scale), (15.f + pulse * 8.f) * dpi_scale, glowA, 32);
			draw->AddCircleFilled(ImVec2(p.x + 820 * dpi_scale, p.y + 25 * dpi_scale), (3.0f + pulse * 1.5f) * dpi_scale, IM_COL32(166, 132, 255, 210), 24);
			draw->AddText(tab_text3, 13 * dpi_scale, ImVec2(p.x + 777 * dpi_scale, p.y + 17 * dpi_scale), IM_COL32(177, 165, 211, 255), "LIVE");

			for (int i = 0; i < 13; ++i)
			{
				const float phase = t * (0.22f + 0.025f * i) + i * 1.73f;
				const float x = p.x + (205.f + std::fmod(i * 53.f + t * (7.f + i % 3), 620.f)) * dpi_scale;
				const float y = p.y + (105.f + std::fmod(i * 47.f + std::sin(phase) * 17.f + t * (3.f + i % 4), 620.f)) * dpi_scale;
				const int alpha = 18 + static_cast<int>((0.5f + 0.5f * std::sin(phase)) * 35.f);
				draw->AddCircleFilled(ImVec2(x, y), (1.0f + (i % 3) * 0.35f) * dpi_scale, IM_COL32(173, 139, 255, alpha), 12);
			}

			// Animated active-section marker in the navigation rail.
			const float markerY = (60.f + Gui::tabs * 57.f) * dpi_scale;
			const float markerGlow = 0.55f + 0.45f * std::sin(t * 3.0f);
			draw->AddRectFilled(ImVec2(p.x + 5 * dpi_scale, p.y + markerY + 3 * dpi_scale),
				ImVec2(p.x + 8 * dpi_scale, p.y + markerY + 37 * dpi_scale),
				IM_COL32(165, 126, 255, static_cast<int>(180 + markerGlow * 75)), 3.f * dpi_scale);
		}


		ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(0 + p.x, 755 * dpi_scale + p.y), ImVec2(855 * dpi_scale + p.x, 755 * dpi_scale + p.y), ImGui::GetColorU32(colors::lite_color), s.WindowRounding);

		//   ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(0 + p.x, 0 + p.y), ImVec2(705 + p.x, 60 + p.y), ImGui::GetColorU32(colors::lite_color), s.WindowRounding);


		ImGui::GetForegroundDrawList()->AddText(tab_text3, 16 * dpi_scale, ImVec2(10 * dpi_scale + p.x, 765 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "PURPLEWIN  /  UI");
		ImGui::GetForegroundDrawList()->AddText(tab_text3, 16 * dpi_scale, ImVec2(790 * dpi_scale + p.x, 765 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "RIGHT SHIFT");
		Gui::tab_alpha = ImClamp(Gui::tab_alpha + (7.f * ImGui::GetIO().DeltaTime * (Gui::tabs == Gui::active_tab ? 1.f : -1.f)), 0.f, 1.f);
		Gui::tab_add = ImClamp(Gui::tab_add + (std::round(50.f) * ImGui::GetIO().DeltaTime * (Gui::tabs == Gui::active_tab ? 1.f : -1.f)), 0.f, 1.f);

		if (Gui::tab_alpha == 0.f && Gui::tab_add == 0.f) Gui::active_tab = Gui::tabs;


		ImGui::PushStyleVar(ImGuiStyleVar_Alpha, Gui::tab_alpha * s.Alpha);

		ImGui::SetCursorPos(ImVec2(203 * dpi_scale, 30 * dpi_scale));

		ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0, 0, 0, 0));
		ImGui::BeginChild("General", ImVec2(717 * dpi_scale, 720 * dpi_scale), false);
		{
			ImGui::PushStyleColor(ImGuiCol_ChildBg, ImGui::GetColorU32(colors::lite_color));
			switch (Gui::active_tab) 
			{
            //Aimbot
			case 0:
			{

				ImGui::BeginChildPos("", ImVec2(620 * dpi_scale, 100 * dpi_scale));
				{
					ImGui::GetForegroundDrawList()->AddText(tab_text3, 26 * dpi_scale, ImVec2(475 * dpi_scale + p.x, 55 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "Legitbot");
					ImGui::GetForegroundDrawList()->AddText(tab_text3, 16 * dpi_scale, ImVec2(405 * dpi_scale + p.x, 85 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "Aim configuration and activation");
				}
				ImGui::EndChild();
				ImGui::SetCursorPosY(120 * dpi_scale);
				ImGui::BeginChildPos("AimBot", ImVec2(300 * dpi_scale, 580 * dpi_scale));
				{
					ImGui::SetWindowFontScale(dpi_scale);
					ImGui::Checkbox("AimBot", &Menu::bAimBot);

					ImGui::Keybind("Aim Bind", &Menu::Aimbot::AimKey, true);

					float FovMin = 0.1f, FovMax = 89.f;
					float SmoothMin = 0.f, SmoothMax = 0.9f;
					//ImGui::SliderFloat("Aim Fov", &AimControl::AimFov, FovMin, FovMax, "%.1f", ImGuiSliderFlags_None);



					//ImGui::SliderFloat("Smooth", &AimControl::Smooth, SmoothMin, SmoothMax, "%.1f", ImGuiSliderFlags_None);

					//int BulletMin = 0, BulletMax = 6;
					//float RecoilMin = 0.f, RecoilMax = 2.f;
					//ImGui::SliderInt("Start Bullet", &AimControl::RCSBullet, BulletMin, BulletMax, "%d", ImGuiSliderFlags_None);
					//ImGui::SliderFloat("RCS Yaw", &AimControl::RCSScale.x, RecoilMin, RecoilMax, "%.1f", ImGuiSliderFlags_None);
					//ImGui::SliderFloat("RCS Pitch", &AimControl::RCSScale.y, RecoilMin, RecoilMax, "%.1f", ImGuiSliderFlags_None);




				}
				ImGui::EndChild();
				ImGui::SetCursorPos(ImVec2(320 * dpi_scale, 120 * dpi_scale));
				ImGui::BeginChildPos("Misc", ImVec2(300 * dpi_scale, 580 * dpi_scale));
				{

					ImGui::SetWindowFontScale(dpi_scale);
					//ImGui::Checkbox("TriggerBot", &MenuConfig::TriggerBot);
					//ImGui::Keybind("Trigger Key", &MenuConfig::TriggerHotKey, true);
					//if (ImGui::Combo("TriggerMode", &MenuConfig::TriggerMode, "Hold\0Toggle"))
					//{
					//}
					//ImGui::Keybind("Trigger Mode", &MenuConfig::TriggerMode, true);


					//ImGui::Checkbox("Visible Check", &MenuConfig::VisibleCheck);
					//ImGui::Checkbox("FovCircle", &MenuConfig::ShowAimFovRange);


					//DWORD TriggerDelayMin = 15, TriggerDelayMax = 170;
					//ImGui::SliderInt("Delay", &TriggerBot::TriggerDelay, TriggerDelayMin, TriggerDelayMax, "%d", ImGuiSliderFlags_None);

					/*
					if (ImGui::Combo("Hitbox", &MenuConfig::AimPosition, "Head\0Neck\0Spine"))
					{
						switch (MenuConfig::AimPosition)
						{
						case 0:
							MenuConfig::AimPositionIndex = BONEINDEX::head;
							break;
						case 1:
							MenuConfig::AimPositionIndex = BONEINDEX::neck_0;
							break;
						case 2:
							MenuConfig::AimPositionIndex = BONEINDEX::spine_1;
							break;
						default:
							break;
						}
					}
					*/

					//ImGui::ColorEdit4("Fov Circle##FovCircleColor", reinterpret_cast<float*>(&MenuConfig::AimFovRangeColor), ImGuiColorEditFlags_NoInputs);
				}
				ImGui::EndChild();

			}
			      break;
			//SkinChanger
			case 1: 
			{
			
			}
			      break;
			//Visual
			case 2: {
				ImGui::BeginChildPos("", ImVec2(620 * dpi_scale, 100 * dpi_scale));
				{
					ImGui::GetForegroundDrawList()->AddText(tab_text3, 26 * dpi_scale, ImVec2(475 * dpi_scale + p.x, 55 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "ESP");
					ImGui::GetForegroundDrawList()->AddText(tab_text3, 16 * dpi_scale, ImVec2(425 * dpi_scale + p.x, 85 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "Player overlay and indicators");
				}
				ImGui::EndChild();
				ImGui::SetCursorPosY(120 * dpi_scale);
				ImGui::BeginChildPos("Esp", ImVec2(300 * dpi_scale, 580 * dpi_scale));
				{
					ImGui::SetWindowFontScale(dpi_scale);

					ImGui::Checkbox("Box", &Menu::ESP::Box);

					ImGui::Combo("BoxType", &Menu::ESP::BoxType, "Rect\0Filled");

					ImGui::Checkbox("HealthBar", &Menu::ESP::Health);

					ImGui::Checkbox("Bone", &Menu::ESP::Bone);

					ImGui::Checkbox("HeadCricle", &Menu::ESP::HeadCricle);

					ImGui::Checkbox("PlayerName", &Menu::ESP::Name);

					ImGui::Checkbox("LineToEnemy", &Menu::ESP::Line);

					ImGui::Combo("LineType", &Menu::ESP::LineType, "Button\0Top");

					ImGui::Checkbox("AimCricle", &Menu::ESP::AimCricle);

					ImGui::Combo("CricleType", &Menu::ESP::CricleType, "Emerey\0Screen");

					ImGui::Checkbox("Glow", &Menu::ESP::Glow);

				}
				ImGui::EndChild();
				ImGui::SetCursorPos(ImVec2(320 * dpi_scale, 120 * dpi_scale));
				ImGui::BeginChildPos("Color", ImVec2(300 * dpi_scale, 580 * dpi_scale));
				{
					ImGui::SetWindowFontScale(dpi_scale);

					if(Menu::ESP::BoxType == 0)
						ImGui::ColorEdit4("Box Color##BoxColor", reinterpret_cast<float*>(&Menu::Color::BoxColor), ImGuiColorEditFlags_NoInputs);
					else
						ImGui::ColorEdit4("Filled Color##FilledColor", reinterpret_cast<float*>(&Menu::Color::FilledColor), ImGuiColorEditFlags_NoInputs);

					ImGui::ColorEdit4("Bone Color##BoneColor", reinterpret_cast<float*>(&Menu::Color::BoneColor), ImGuiColorEditFlags_NoInputs);
					ImGui::ColorEdit4("HeadCricle Color##HeadCricleColor", reinterpret_cast<float*>(&Menu::Color::HeadCricleColor), ImGuiColorEditFlags_NoInputs);
					ImGui::ColorEdit4("Eye Ray Color##EyeRay", reinterpret_cast<float*>(&Menu::Color::EyeRayColor), ImGuiColorEditFlags_NoInputs);
					ImGui::ColorEdit4("Name Color Color##Name", reinterpret_cast<float*>(&Menu::Color::NameColor), ImGuiColorEditFlags_NoInputs);
					ImGui::ColorEdit4("Line to enemy Color##LineToEnemyColor", reinterpret_cast<float*>(&Menu::Color::LineColor), ImGuiColorEditFlags_NoInputs);
					ImGui::ColorEdit4("AimCricle Color##AimCricle", reinterpret_cast<float*>(&Menu::Color::AimCricleColor), ImGuiColorEditFlags_NoInputs);
					ImGui::ColorEdit4("Health Color##Health", reinterpret_cast<float*>(&Menu::Color::HealthColor), ImGuiColorEditFlags_NoInputs);

				}
				ImGui::EndChild();
			}
				  break;
			//Misc
			case 3: {
				ImGui::BeginChildPos("", ImVec2(620 * dpi_scale, 100 * dpi_scale));
				{
					ImGui::GetForegroundDrawList()->AddText(tab_text3, 26 * dpi_scale, ImVec2(450 * dpi_scale + p.x, 55 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "Miscellaneous");
					ImGui::GetForegroundDrawList()->AddText(tab_text3, 16 * dpi_scale, ImVec2(390 * dpi_scale + p.x, 85 * dpi_scale + p.y), ImColor(255, 255, 255, 255), "Modify menu games and other functions");
				}
				ImGui::EndChild();
				ImGui::SetCursorPosY(120 * dpi_scale);
				ImGui::BeginChildPos("Misc", ImVec2(620 * dpi_scale, 580 * dpi_scale));
				{
					ImGui::SetWindowFontScale(dpi_scale);

					ImGui::Checkbox("RanderHack", &Menu::Misc::Rander);

				}
				ImGui::EndChild();
			}
			      break;
			//Comfig
			case 4:
			{
				ImGui::BeginChildPos("Profiles", ImVec2(620 * dpi_scale, 400 * dpi_scale));
				{
					ImGui::SetWindowFontScale(dpi_scale);
					ImGui::Text("CONFIG PROFILES");
					ImGui::TextDisabled("Profiles are stored locally in PurpleWIN\\configs.");
					ImGui::Spacing();
					ImGui::SetNextItemWidth(280 * dpi_scale);
					ImGui::InputText("Profile name", g_configName, sizeof(g_configName));
					ImGui::Spacing();
					if (ImGui::Button("Save profile", ImVec2(135 * dpi_scale, 34 * dpi_scale))) SavePurpleConfig();
					ImGui::SameLine();
					if (ImGui::Button("Load profile", ImVec2(135 * dpi_scale, 34 * dpi_scale))) LoadPurpleConfig();
					ImGui::Spacing();
					ImGui::TextWrapped("%s", g_configStatus);
				}
				ImGui::EndChild();
			}
			      break;
			}
			ImGui::PopStyleColor(1);

			ImGui::Spacing();

			ImGui::EndChild();

			ImGui::PopStyleColor(1);
		}
		//if (animated_background)
			//Particles();
		ImGui::PopStyleVar(1);

	}
	ImGui::End();
}
