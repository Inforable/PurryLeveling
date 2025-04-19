#include "../include/imgui/imgui.h"
#include "../include/imgui/backends/imgui_impl_glfw.h"
#include "../include/imgui/backends/imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>

int main()
{
    // Initialize GLFW
    if (!glfwInit())
        return -1;
    GLFWwindow *window = glfwCreateWindow(800, 600, "ZZZ", NULL, NULL);
    if (!window)
        return -1;
    glfwMakeContextCurrent(window);

    // Initialize ImGui
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    // Setup style overrides for a colorful vibe
    ImGui::StyleColorsDark();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    // Main loop - Main Menu similar to Stardew Valley style but simple and colorful.
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        // Start the new frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Draw colorful background as gradient
        ImDrawList *bgDrawList = ImGui::GetBackgroundDrawList();
        ImVec2 displaySize = ImGui::GetIO().DisplaySize;
        bgDrawList->AddRectFilledMultiColor(
            ImVec2(0, 0), displaySize,
            IM_COL32(255, 150, 50, 255),  // Top-left (warm orange)
            IM_COL32(255, 100, 50, 255),  // Top-right
            IM_COL32(50, 100, 255, 255),  // Bottom-right (cool blue)
            IM_COL32(50, 150, 255, 255)); // Bottom-left

        // Create a full-screen window for the main menu without background and borders.
        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(displaySize);
        ImGui::Begin("MainMenu", nullptr,
                     ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove |
                         ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

        // Add some vertical spacing
        ImGui::Dummy(ImVec2(0, 80));

        // Draw the game title "ZZZ" with a shadow for depth
        {
            const char *title = "ZZZ";
            ImVec2 titleSize = ImGui::CalcTextSize(title);
            float titleX = (displaySize.x - titleSize.x) * 0.5f;
            // Draw shadow
            ImGui::GetWindowDrawList()->AddText(ImVec2(titleX + 2, 80 + 2),
                                                IM_COL32(0, 0, 0, 150), title);
            // Draw title
            ImGui::GetWindowDrawList()->AddText(ImVec2(titleX, 80),
                                                IM_COL32(255, 255, 255, 255), title);
        }
        ImGui::Dummy(ImVec2(0, 120)); // Space between title and buttons

        // Button dimensions
        float buttonWidth = 220.0f;
        float buttonHeight = 60.0f;
        float buttonX = (displaySize.x - buttonWidth) * 0.5f;

        // Start Game Button with custom styling
        ImGui::SetCursorPosX(buttonX);
        if (ImGui::Button("Start Game", ImVec2(buttonWidth, buttonHeight)))
        {
            // TODO: Transition to the actual game scene.
        }
        ImGui::Dummy(ImVec2(0, 30));

        // Options Button with custom styling
        ImGui::SetCursorPosX(buttonX);
        if (ImGui::Button("Options", ImVec2(buttonWidth, buttonHeight)))
        {
            // TODO: Transition to options menu.
        }
        ImGui::Dummy(ImVec2(0, 30));

        // Exit Button with custom styling
        ImGui::SetCursorPosX(buttonX);
        if (ImGui::Button("Exit", ImVec2(buttonWidth, buttonHeight)))
        {
            glfwSetWindowShouldClose(window, true);
        }

        ImGui::End();

        // Render everything
        ImGui::Render();
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}