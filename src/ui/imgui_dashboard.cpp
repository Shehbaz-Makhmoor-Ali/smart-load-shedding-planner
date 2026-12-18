#include <cmath>
#include "simulation.h"

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include <GLFW/glfw3.h>

#include <algorithm>
#include <cstdio>

#include <iostream>
#include <string>
#include <vector>

static int selectedArea = 1;
static int selectedLine = 0;
static int supplyValue = 120;
static bool running = false;
static int page = 0;
static double lastStep = 0.0;

static ImVec4 navy(0.035f, 0.055f, 0.10f, 1.0f);
static ImVec4 panel(0.075f, 0.105f, 0.16f, 1.0f);
static ImVec4 teal(0.0f, 0.78f, 0.70f, 1.0f);

static void ApplyTheme() {
    ImGui::StyleColorsDark();
    ImGuiStyle& s = ImGui::GetStyle();

    s.WindowRounding = 12;
    s.ChildRounding = 11;
    s.FrameRounding = 7;
    s.PopupRounding = 8;
    s.ScrollbarRounding = 8;
    s.GrabRounding = 7;
    s.WindowPadding = ImVec2(18, 18);
    s.FramePadding = ImVec2(12, 9);
    s.ItemSpacing = ImVec2(12, 12);
    s.WindowBorderSize = 0;
    s.ChildBorderSize = 1;
    s.FrameBorderSize = 0;

    ImVec4* c = s.Colors;

    c[ImGuiCol_Text] = ImVec4(.88f, .93f, .97f, 1);
    c[ImGuiCol_TextDisabled] = ImVec4(.42f, .52f, .62f, 1);
    c[ImGuiCol_WindowBg] = ImVec4(.025f, .04f, .075f, 1);
    c[ImGuiCol_ChildBg] = ImVec4(.045f, .065f, .105f, 1);
    c[ImGuiCol_PopupBg] = ImVec4(.055f, .08f, .12f, 1);
    c[ImGuiCol_Border] = ImVec4(.12f, .20f, .27f, .8f);

    c[ImGuiCol_FrameBg] = ImVec4(.08f, .12f, .17f, 1);
    c[ImGuiCol_FrameBgHovered] = ImVec4(.10f, .22f, .25f, 1);
    c[ImGuiCol_FrameBgActive] = ImVec4(.08f, .29f, .30f, 1);

    c[ImGuiCol_TitleBg] = ImVec4(.025f, .04f, .075f, 1);
    c[ImGuiCol_TitleBgActive] = ImVec4(.025f, .04f, .075f, 1);

    c[ImGuiCol_Button] = ImVec4(.02f, .32f, .32f, 1);
    c[ImGuiCol_ButtonHovered] = ImVec4(.02f, .48f, .45f, 1);
    c[ImGuiCol_ButtonActive] = ImVec4(.02f, .65f, .58f, 1);

    c[ImGuiCol_Header] = ImVec4(.02f, .30f, .30f, .65f);
    c[ImGuiCol_HeaderHovered] = ImVec4(.02f, .42f, .40f, .8f);
    c[ImGuiCol_HeaderActive] = ImVec4(.02f, .50f, .46f, 1);

    c[ImGuiCol_CheckMark] = ImVec4(.10f, .95f, .78f, 1);
    c[ImGuiCol_SliderGrab] = ImVec4(.05f, .75f, .68f, 1);
    c[ImGuiCol_SliderGrabActive] = ImVec4(.10f, .95f, .82f, 1);

    c[ImGuiCol_Separator] = ImVec4(.12f, .23f, .29f, 1);
    c[ImGuiCol_SeparatorHovered] = ImVec4(.05f, .75f, .68f, 1);
    c[ImGuiCol_TableHeaderBg] = ImVec4(.06f, .12f, .17f, 1);
    c[ImGuiCol_TableRowBg] = ImVec4(.04f, .07f, .11f, 1);
    c[ImGuiCol_TableRowBgAlt] = ImVec4(.055f, .09f, .13f, 1);

    c[ImGuiCol_NavHighlight] = ImVec4(.05f, .85f, .72f, 1);
}

static const char* PriorityName(Priority p) {
    switch (p) {
        case Priority::Critical: return "Critical";
        case Priority::Essential: return "Essential";
        case Priority::Residential: return "Residential";
        case Priority::Industrial: return "Industrial";
    }
    return "Unknown";
}

static const AreaView* FindArea(const std::vector<AreaView>& areas, int id) {
    for (const auto& a : areas)
        if (a.id == id) return &a;
    return nullptr;
}

static void KPI(const char* label, const char* value, const char* detail) {
    ImGui::BeginChild(label, ImVec2(0, 112), true);

    ImDrawList* draw = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetWindowPos();
    ImVec2 sz = ImGui::GetWindowSize();

    draw->AddRectFilled(
        ImVec2(p.x, p.y),
        ImVec2(p.x + 3, p.y + sz.y),
        IM_COL32(0, 210, 180, 255), 3
    );

    ImGui::TextDisabled("%s", label);
    ImGui::Spacing();
    ImGui::TextColored(ImVec4(.12f, .95f, .79f, 1), "%s", value);
    ImGui::TextDisabled("%s", detail);

    ImGui::EndChild();
}

static void DrawGrid(Simulation& sim) {
    auto areas = sim.areas();
    auto lines = sim.lines();

    ImGui::Text("POWER GRID");
    ImGui::SameLine();
    ImGui::TextDisabled("| Select a node to inspect it");
    ImGui::Spacing();

    ImVec2 size = ImGui::GetContentRegionAvail();
    size.y = std::max(350.0f, size.y);

    ImGui::BeginChild("GridCanvas", size, true,
        ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse);

    ImVec2 origin = ImGui::GetCursorScreenPos();
    ImVec2 canvas = ImGui::GetContentRegionAvail();
    canvas.y = std::max(330.0f, canvas.y);

    ImGui::InvisibleButton("grid_interaction", canvas);
    ImDrawList* draw = ImGui::GetWindowDrawList();

    draw->AddRectFilled(origin,
        ImVec2(origin.x + canvas.x, origin.y + canvas.y),
        IM_COL32(12, 22, 37, 255), 8);

    auto position = [&](const AreaView& a) {
    float leftMargin = 65.0f;
    float rightMargin = 65.0f;
    float topMargin = 40.0f;
    float bottomMargin = 65.0f;

    float x = leftMargin +
        (a.x - 70.0f) / 510.0f *
        (canvas.x - leftMargin - rightMargin);

    float y = topMargin +
        (a.y - 50.0f) / 500.0f *
        (canvas.y - topMargin - bottomMargin);

    return ImVec2(origin.x + x, origin.y + y);
};

    for (const auto& line : lines) {
        const AreaView* a = FindArea(areas, line.fromId);
        const AreaView* b = FindArea(areas, line.toId);
        if (!a || !b) continue;

        ImU32 color = line.working
            ? IM_COL32(0, 190, 160, 255)
            : IM_COL32(220, 75, 75, 255);

        draw->AddLine(position(*a), position(*b), IM_COL32(0, 210, 180, 45), 9.0f);
        draw->AddLine(position(*a), position(*b), color, 3.0f);
    }

    for (const auto& a : areas) {
        ImVec2 p = position(a);
        ImU32 color = a.powered
            ? IM_COL32(0, 205, 145, 255)
            : IM_COL32(220, 85, 75, 255);

        draw->AddCircleFilled(p, 25, IM_COL32(0, 210, 180, 28));
        draw->AddCircleFilled(p, 17, color);
        draw->AddCircle(p, 19, IM_COL32(235, 245, 250, 255), 0, 2);
        draw->AddText(ImVec2(p.x - 28, p.y + 23),
            IM_COL32(235, 240, 245, 255), a.name.c_str());

        if (ImGui::IsItemHovered() &&
            ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
            // Selection is handled below using the canvas mouse position.
        }
    }

    if (ImGui::IsItemHovered() &&
        ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
        ImVec2 mouse = ImGui::GetIO().MousePos;
        float best = 30.0f;
        for (const auto& a : areas) {
            ImVec2 p = position(a);
            float dx = mouse.x - p.x;
            float dy = mouse.y - p.y;
            float distance = dx * dx + dy * dy;
            if (distance < best * best) {
                best = std::sqrt(distance);
                selectedArea = a.id;
            }
        }
    }

    ImGui::EndChild();
}

static void DrawOverview(Simulation& sim) {
    auto areas = sim.areas();
    int powered = 0;
    int demand = 0;

    for (const auto& a : areas) {
        if (a.powered) {
            powered++;
            demand += a.demandMW;
        }
    }

    ImGui::Text("SYSTEM OVERVIEW");
    ImGui::TextDisabled("Smart Load-Shedding Planner | Live simulation");
    ImGui::Spacing();

    if (ImGui::BeginTable("kpis", 4)) {
        ImGui::TableNextColumn();
        char hour[32]; std::snprintf(hour, sizeof(hour), "%d", sim.hour());
        KPI("SIMULATION HOUR", hour, "Current hour");

        ImGui::TableNextColumn();
        char supply[32]; std::snprintf(supply, sizeof(supply), "%d MW", sim.supplyMW());
        KPI("AVAILABLE SUPPLY", supply, "Grid capacity");

        ImGui::TableNextColumn();
        char power[32]; std::snprintf(power, sizeof(power), "%d / %d", powered, (int)areas.size());
        KPI("POWERED AREAS", power, "Active locations");

        ImGui::TableNextColumn();
        char load[32]; std::snprintf(load, sizeof(load), "%d MW", demand);
        KPI("POWERED DEMAND", load, "Current allocation");
        ImGui::EndTable();
    }

    ImGui::Spacing();
    ImGui::BeginChild("controls", ImVec2(0, 85), true);
    ImGui::Text("SIMULATION CONTROL");
    ImGui::SameLine();

    if (ImGui::Button(running ? "PAUSE" : "RUN", ImVec2(100, 32))) {
        running = !running;
        lastStep = glfwGetTime();
    }

    ImGui::SameLine();
    if (ImGui::Button("NEXT HOUR", ImVec2(120, 32))) {
        sim.step();
    }

    ImGui::SameLine();
    if (ImGui::Button("UNDO", ImVec2(100, 32))) {
        sim.undo();
    }

    ImGui::SameLine();
    ImGui::TextDisabled(running ? "Simulation running" : "Simulation paused");
    ImGui::EndChild();

    ImGui::Spacing();
    DrawGrid(sim);
}

static void DrawOperations(Simulation& sim) {
    auto areas = sim.areas();
    auto lines = sim.lines();

    ImGui::Text("OPERATIONS CONTROL");
    ImGui::TextDisabled("Manage supply, area power and grid faults.");
    ImGui::Separator();

    ImGui::Text("POWER SUPPLY");
    int newSupply = supplyValue;
    if (ImGui::SliderInt("Available MW", &newSupply, 20, 300)) {
        supplyValue = newSupply;
        sim.setSupply(supplyValue);
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Text("AREA MANAGEMENT");

    std::vector<const char*> areaNames;
    for (const auto& a : areas) areaNames.push_back(a.name.c_str());

    int areaIndex = 0;
    for (int i = 0; i < (int)areas.size(); i++)
        if (areas[i].id == selectedArea) areaIndex = i;

    if (!areaNames.empty() &&
        ImGui::Combo("Select area", &areaIndex,
            areaNames.data(), (int)areaNames.size())) {
        selectedArea = areas[areaIndex].id;
    }

    const AreaView* selected = FindArea(areas, selectedArea);
    if (selected) {
        ImGui::Text("Priority: %s", PriorityName(selected->priority));
        ImGui::Text("Demand: %d MW", selected->demandMW);
        ImGui::Text("Status: %s", selected->powered ? "Powered" : "Not powered");
        ImGui::Text("Hours without power: %d", selected->hoursOffToday);

        if (ImGui::Button("FORCE POWER ON", ImVec2(170, 35)))
            sim.forcePower(selectedArea, true);

        ImGui::SameLine();
        if (ImGui::Button("FORCE POWER OFF", ImVec2(170, 35)))
            sim.forcePower(selectedArea, false);
    }

    ImGui::Spacing();
    ImGui::Separator();
    ImGui::Text("GRID LINE MANAGEMENT");

    if (!lines.empty()) {
        if (selectedLine >= (int)lines.size()) selectedLine = 0;

        std::vector<std::string> lineLabels;
        std::vector<const char*> lineOptions;
        for (const auto& l : lines) {
            lineLabels.push_back("Area " + std::to_string(l.fromId) +
                " <-> Area " + std::to_string(l.toId));
        }
        for (const auto& label : lineLabels)
            lineOptions.push_back(label.c_str());

        ImGui::Combo("Select line", &selectedLine,
            lineOptions.data(), (int)lineOptions.size());

        const auto& line = lines[selectedLine];
        ImGui::Text("Connection status: %s",
            line.working ? "Working" : "Failed");

        if (ImGui::Button("FAIL SELECTED LINE", ImVec2(190, 35)))
            sim.failLine(line.fromId, line.toId);

        ImGui::SameLine();
        if (ImGui::Button("REPAIR NEXT LINE", ImVec2(190, 35)))
            sim.repairNext();
    }

    ImGui::Spacing();
    if (ImGui::Button("UNDO LAST ACTION", ImVec2(190, 35)))
        sim.undo();

    ImGui::TextDisabled("Power changes are reflected by the simulation on its next step.");
}

static void DrawReports(Simulation& sim) {
    ImGui::Text("SIMULATION REPORTS");
    ImGui::TextDisabled("Area ranking by accumulated hours without power.");
    ImGui::Separator();

    auto ranked = sim.rankByHoursOff();

    if (ImGui::BeginTable("report_table", 5,
        ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg |
        ImGuiTableFlags_Resizable | ImGuiTableFlags_ScrollY,
        ImVec2(0, 400))) {

        ImGui::TableSetupColumn("Area");
        ImGui::TableSetupColumn("Priority");
        ImGui::TableSetupColumn("Demand");
        ImGui::TableSetupColumn("Hours Off");
        ImGui::TableSetupColumn("Status");
        ImGui::TableHeadersRow();

        for (const auto& a : ranked) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn(); ImGui::Text("%s", a.name.c_str());
            ImGui::TableNextColumn(); ImGui::Text("%s", PriorityName(a.priority));
            ImGui::TableNextColumn(); ImGui::Text("%d MW", a.demandMW);
            ImGui::TableNextColumn(); ImGui::Text("%d", a.hoursOffToday);
            ImGui::TableNextColumn();
            ImGui::TextColored(a.powered ? teal : ImVec4(1, .35f, .3f, 1),
                "%s", a.powered ? "Powered" : "Off");
        }

        ImGui::EndTable();
    }

    ImGui::Spacing();
    ImGui::Text("Current simulation hour: %d", sim.hour());
    ImGui::Text("Available supply: %d MW", sim.supplyMW());
}

int main() {
    if (!glfwInit()) return 1;

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);

    GLFWwindow* window = glfwCreateWindow(
        1440, 900, "Smart Load-Shedding Planner", nullptr, nullptr);

    if (!window) {
        glfwTerminate();
        return 1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    ApplyTheme();

    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init("#version 130");

    Simulation simulation;
    simulation.load("data/areas.csv", "data/lines.csv");
    supplyValue = simulation.supplyMW();

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        if (running && glfwGetTime() - lastStep >= 1.5) {
            simulation.step();
            lastStep = glfwGetTime();
        }

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(io.DisplaySize);

        ImGui::Begin("MainDashboard", nullptr,
            ImGuiWindowFlags_NoTitleBar |
            ImGuiWindowFlags_NoResize |
            ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_NoCollapse);

        ImGui::BeginChild("Sidebar", ImVec2(225, 0), true);
        ImGui::TextColored(ImVec4(.10f, .95f, .80f, 1), "SMART GRID");
        ImGui::Spacing();
        ImGui::TextDisabled("LOAD-SHEDDING PLANNER");
        ImGui::Spacing();
        ImGui::Separator();
        ImGui::Spacing();

        if (ImGui::Selectable("  Overview", page == 0)) page = 0;
        if (ImGui::Selectable("  Grid Network", page == 1)) page = 1;
        if (ImGui::Selectable("  Operations", page == 2)) page = 2;
        if (ImGui::Selectable("  Reports", page == 3)) page = 3;

        ImGui::SetCursorPosY(ImGui::GetWindowHeight() - 65);
        ImGui::Separator();
        ImGui::TextDisabled("Dear ImGui Interface");
        ImGui::TextDisabled("C++ Simulation");
        ImGui::EndChild();

        ImGui::SameLine();

        ImGui::BeginChild("MainContent", ImVec2(0, 0), false);

        if (page == 0) DrawOverview(simulation);
        else if (page == 1) DrawGrid(simulation);
        else if (page == 2) DrawOperations(simulation);
        else DrawReports(simulation);

        ImGui::EndChild();
        ImGui::End();

        ImGui::Render();

        int displayW, displayH;
        glfwGetFramebufferSize(window, &displayW, &displayH);
        glViewport(0, 0, displayW, displayH);
        glClearColor(0.025f, 0.04f, 0.07f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
        glfwSwapBuffers(window);
    }

    ImGui_ImplOpenGL3_Shutdown();
    if (!simulation.saveUsageLog()) {
        std::cerr << "Warning: Could not save data/usage_log.csv" << std::endl;
    }

    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}






