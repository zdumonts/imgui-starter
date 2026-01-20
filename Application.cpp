#include "Application.h"
#include "imgui/imgui.h"
#include "Logger.h"

namespace ClassGame {
        //
        // our global variables
        //

        //
        // game starting point
        // this is called by the main render loop in main.cpp
        //
        void GameStartUp() 
        {
            // Initialize logging system
            Logger& logger = Logger::GetInstance();
            logger.SetLevel(1); // 1 - shows all levels of messages, 2 - shows warnings and errors, 3 - only shows errors
            logger.SetLogFile("log.txt"); // sets the name of the file that stores the logs
            logger.LogInfo("Game started successfully");
            logger.LogGameEvent("Application initialized");
        }

        //
        // game render loop
        // this is called by the main render loop in main.cpp
        //
        void RenderGame() 
        {
            ImGui::DockSpaceOverViewport();
            ImGui::ShowDemoWindow();

            ImGui::Begin("ImGui Log Demo");
            ImGui::LogButtons();

            DrawLogWindow();

            if (ImGui::Button("Copy \"Hello, world!\" to clipboard"))
            {
                ImGui::LogToClipboard();
                ImGui::LogText("Hello, world!");
                ImGui::LogFinish();
            }
            ImGui::End();
        }

        //
        // end turn is called by the game code at the end of each turn
        // this is where we check for a winner
        //
        void EndOfTurn() 
        {
        }

        //
        // added this function that draws the game log
        //
        void DrawLogWindow() {
            Logger& logger = Logger::GetInstance();

            ImGui::Begin("Game Log");

            if (ImGui::Button("Clear")) {
                const_cast<std::vector<std::pair<logtype, std::string>>&>(
                    logger.GetMessages()).clear();
            }

            ImGui::SameLine();
            if (ImGui::Button("Test Info"))
                logger.LogInfo("This is a test info message");

            ImGui::SameLine();
            if (ImGui::Button("Test Warning"))
                logger.LogWarning("This is a test warning message");

            ImGui::SameLine();
            if (ImGui::Button("Test Error"))
                logger.LogError("This is a test error message");

            ImGui::Separator();

            ImGui::BeginChild("LogRegion", ImVec2(0, 0), false,
                ImGuiWindowFlags_HorizontalScrollbar);

            const auto& logs = Logger::GetInstance().GetMessages();
            for (const auto& [logtype, text] : logs) {
                switch(logtype) {
                    case logtype::Info : ImGui::TextColored(ImVec4(1,1,1,1), "%s", text.c_str());
                    break;
                    case logtype::Warning : ImGui::TextColored(ImVec4(1,1,0,1), "%s", text.c_str());
                    break;
                    case logtype::Error : ImGui::TextColored(ImVec4(1,0,0,1), "%s", text.c_str());
                    break;
                    case logtype::Game : ImGui::TextColored(ImVec4(0,1,0,1), "%s", text.c_str());
                    break;
                }
            }

            ImGui::EndChild();
            ImGui::End();
        }
}