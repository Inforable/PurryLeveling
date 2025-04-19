#include "../include/imgui/imgui.h"
#include "../include/imgui/backends/imgui_impl_glfw.h"
#include "../include/imgui/backends/imgui_impl_opengl3.h"

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <cmath>
#include "../include/gui/texture_loader.h"
#include <string>

int main()
{
    // Initialize GLFW
    if (!glfwInit())
        return -1;
    GLFWwindow *window = glfwCreateWindow(800, 600, "ZZZ - Soldier Idle", NULL, NULL);
    if (!window)
        return -1;
    glfwMakeContextCurrent(window);

    // Initialize GLEW
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK)
        return -1;

    // Setup ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO &io = ImGui::GetIO();
    (void)io;
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    // Load the sprite sheet texture.
    // Sprite sheet: assets/images/character/Soldier.Idle.png (dimensions: 500x100 pixels)
    GLuint texSoldierIdle = LoadTextureFromFile("assets/images/character/Soldier-Idle.png");

    // Animation parameters
    const int numFrames = 6;
    const float frameWidth = 100.0f;    // Width of one frame
    const float frameHeight = 100.0f;   // Height of one frame
    const float textureWidth = 600.0f;  // Full sheet width
    const float textureHeight = 100.0f; // Full sheet height
    const float fps = 6.0f;             // Animation speed

    // Main loop
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        // Start a new ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Compute UV coordinates as before
        int currentFrame = static_cast<int>(ImGui::GetTime() * fps) % numFrames;
        float uv_x0 = (currentFrame * frameWidth) / textureWidth;
        float uv_x1 = ((currentFrame + 1) * frameWidth) / textureWidth;
        ImVec2 uv0(uv_x0, 0.0f);
        ImVec2 uv1(uv_x1, 1.0f);

        // Force window size to match the scaled image size
        ImGui::SetNextWindowSize(ImVec2(frameWidth * 4, frameHeight * 4));
        ImGui::SetNextWindowBgAlpha(0.0f);
        ImGui::Begin("##SoldierIdleAnimation", NULL, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

        // 1) get & floor the draw position
        ImVec2 pos = ImGui::GetCursorScreenPos();
        pos.x = floorf(pos.x);
        pos.y = floorf(pos.y);

        // 2) compute the target size
        ImVec2 size = ImVec2(frameWidth * 4.0f, frameHeight * 4.0f);

        // 3) issue the draw call with UVs
        ImGui::GetWindowDrawList()->AddImage(
            (ImTextureID)(intptr_t)texSoldierIdle,
            pos,
            ImVec2(pos.x + size.x, pos.y + size.y),
            uv0, uv1);

        // 4) advance ImGui’s layout cursor by the same amount
        ImGui::Dummy(size);

        ImGui::End();

        // Rendering
        ImGui::Render();
        glViewport(0, 0, 800, 600);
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