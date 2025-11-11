#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"
#include "implot.h"
#include <stdio.h>
#include <GLFW/glfw3.h>
#include <functional>
#include <sstream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <cmath>
#include "integration_calculator.h"

#if defined(IMGUI_IMPL_OPENGL_ES2)
#include <GLES2/gl2.h>
#endif
#include <GLFW/glfw3.h>

#if defined(_MSC_VER) && (_MSC_VER >= 1900) && !defined(IMGUI_DISABLE_WIN32_FUNCTIONS)
#pragma comment(lib, "legacy_stdio_definitions")
#endif

// Suppress OpenGL deprecation warnings on macOS
#ifdef __APPLE__
#define GL_SILENCE_DEPRECATION
#endif

static void glfw_error_callback(int error, const char* description)
{
    fprintf(stderr, "GLFW Error %d: %s\n", error, description);
}

int main(int, char**)
{
    // Setup window
    glfwSetErrorCallback(glfw_error_callback);
    if (!glfwInit())
        return 1;

    // Decide GL+GLSL versions
#if defined(IMGUI_IMPL_OPENGL_ES2)
    const char* glsl_version = "#version 100";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
    glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
#elif defined(__APPLE__)
    const char* glsl_version = "#version 150";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 2);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#else
    const char* glsl_version = "#version 130";
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 0);
#endif

    // Create window with graphics context
    GLFWwindow* window = glfwCreateWindow(1200, 800, "Numerical Integration Calculator", NULL, NULL);
    if (window == NULL)
        return 1;
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1); // Enable vsync

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImPlot::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;

    // Setup Dear ImGui style
    ImGui::StyleColorsDark();

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window, true);
    ImGui_ImplOpenGL3_Init(glsl_version);

    // Static data
    static const char* methodLabels[] = {
        "Trapezoidal Rule",
        "Simpson's 1/3rd Rule",
        "Simpson's 3/8th Rule"
    };

    static const char* functionLabels[] = {
        "sin(x)",
        "1/(1+x²)",
        "x/(1+x²)",
        "x²",
        "e^x",
        "cos(x)",
        "tanh(x)",
        "sinh(x)",
        "cosh(x)",
        "x³",
        "sqrt(1+x²)",
        "ln(1+x²)",
        "arctan(x)",
        "1/sqrt(1+x²)",
        "e^{-x²}",
        "|x|",
        "sin(x)/x",
        "1/(1+e^{-x})",
        "x·sin(x)",
        "e^{-|x|}"
    };

    static double (*functionPointers[])(double) = {
        f1, f2, f3, f4, f5,
        f6, f7, f8, f9, f10,
        f11, f12, f13, f14, f15,
        f16, f17, f18, f19, f20
    };

    constexpr int functionCount = IM_ARRAYSIZE(functionLabels);

    // Application state
    int selected_method = 0;
    int selected_function = 0;
    char lower_limit[64] = "0";
    char upper_limit[64] = "3.14159";
    char intervals[64] = "10";
    bool show_results = false;
    IntegrationResult last_result;
    std::string result_text;
    std::string error_message;

    // Main loop
    while (!glfwWindowShouldClose(window))
    {
        glfwPollEvents();

        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        // Main control window
        ImGui::Begin("Controls", NULL, ImGuiWindowFlags_AlwaysAutoResize);
        
        ImGui::Text("Integration Method:");
        ImGui::Combo("##method", &selected_method, methodLabels, IM_ARRAYSIZE(methodLabels));
        
        ImGui::Spacing();
        ImGui::Text("Function:");
        ImGui::Combo("##function", &selected_function, functionLabels, functionCount);
        
        ImGui::Spacing();
        ImGui::Text("Lower Limit (a):");
        ImGui::InputText("##lower", lower_limit, IM_ARRAYSIZE(lower_limit));
        
        ImGui::Text("Upper Limit (b):");
        ImGui::InputText("##upper", upper_limit, IM_ARRAYSIZE(upper_limit));
        
        ImGui::Text("Number of Intervals (n):");
        ImGui::InputText("##intervals", intervals, IM_ARRAYSIZE(intervals));
        
        ImGui::Spacing();
        if (ImGui::Button("Calculate", ImVec2(200, 30))) {
            // Parse inputs
            double a = std::atof(lower_limit);
            double b = std::atof(upper_limit);
            int n = std::atoi(intervals);

            // Validate
            if (a >= b) {
                error_message = "Lower limit must be less than upper limit!";
                show_results = false;
            } else if (n <= 0) {
                error_message = "Number of intervals must be greater than 0!";
                show_results = false;
            } else if (selected_function < 0 || selected_function >= functionCount) {
                error_message = "Invalid function selection!";
                show_results = false;
            } else {
                std::function<double(double)> f = functionPointers[selected_function];
                bool method_valid = true;

                switch (selected_method) {
                    case 0:
                        last_result = TrapezoidalFormula(f, a, b, n);
                        break;
                    case 1:
                        last_result = SimpsonFormula1by3(f, a, b, n);
                        break;
                    case 2:
                        last_result = SimpsonFormula3by8(f, a, b, n);
                        break;
                    default:
                        error_message = "Invalid method selection!";
                        show_results = false;
                        method_valid = false;
                        break;
                }

                if (method_valid) {
                    if (last_result.success) {
                        // Format result text
                        std::ostringstream oss;
                        oss << std::fixed << std::setprecision(10);
                        oss << "Method: " << methodLabels[selected_method] << "\n";
                        oss << "Function: " << getFunctionName(selected_function + 1) << "\n";
                        oss << "Lower Limit (a): " << a << "\n";
                        oss << "Upper Limit (b): " << b << "\n";
                        oss << "Intervals (n): " << n << "\n";
                        oss << "Step Size (h): " << std::setprecision(6) << last_result.h << "\n\n";
                        oss << "Result: " << std::setprecision(10) << last_result.result;
                        result_text = oss.str();
                        show_results = true;
                        error_message.clear();
                    } else {
                        error_message = last_result.errorMessage;
                        show_results = false;
                    }
                }
            }
        }

        ImGui::SameLine();
        if (ImGui::Button("Clear", ImVec2(200, 30))) {
            strcpy(lower_limit, "0");
            strcpy(upper_limit, "3.14159");
            strcpy(intervals, "10");
            selected_method = 0;
            selected_function = 0;
            show_results = false;
            error_message = "";
        }
        
        // Show error if any
        if (!error_message.empty()) {
            ImGui::Spacing();
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.0f, 0.0f, 1.0f));
            ImGui::TextWrapped("Error: %s", error_message.c_str());
            ImGui::PopStyleColor();
        }
        
        // Show results
        if (show_results) {
            ImGui::Spacing();
            ImGui::Separator();
            ImGui::Spacing();
            ImGui::Text("Results:");
            ImGui::TextWrapped("%s", result_text.c_str());
            
            // Show X and Y values in a table
            ImGui::Spacing();
            if (ImGui::BeginTable("Values", 3, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY, ImVec2(0, 200))) {
                ImGui::TableSetupColumn("i", ImGuiTableColumnFlags_WidthFixed, 50.0f);
                ImGui::TableSetupColumn("X[i]", ImGuiTableColumnFlags_WidthFixed, 150.0f);
                ImGui::TableSetupColumn("Y[i]", ImGuiTableColumnFlags_WidthFixed, 150.0f);
                ImGui::TableSetupScrollFreeze(0, 1);
                ImGui::TableHeadersRow();
                
                for (size_t i = 0; i < last_result.xValues.size(); i++) {
                    ImGui::TableNextRow();
                    ImGui::TableSetColumnIndex(0);
                    ImGui::Text("%zu", i);
                    ImGui::TableSetColumnIndex(1);
                    ImGui::Text("%.6f", last_result.xValues[i]);
                    ImGui::TableSetColumnIndex(2);
                    ImGui::Text("%.6f", last_result.yValues[i]);
                }
                ImGui::EndTable();
            }
        }
        
        ImGui::End();

        // Plot window - show graph with area visualization
        if (show_results && last_result.success) {
            ImGui::Begin("Graph - Integration Area", NULL, ImGuiWindowFlags_AlwaysAutoResize);
            
            int clampedFunctionIndex = std::clamp(selected_function, 0, functionCount - 1);
            double (*plot_func)(double) = functionPointers[clampedFunctionIndex];

            // Prepare data for smooth curve
            double a = last_result.xValues.front();
            double b = last_result.xValues.back();
            const int plot_points = 500;
            std::vector<double> x_plot(plot_points);
            std::vector<double> y_plot(plot_points);
            
            for (int i = 0; i < plot_points; i++) {
                x_plot[i] = a + (b - a) * i / (plot_points - 1.0);
                y_plot[i] = plot_func(x_plot[i]);
            }
            
            // Find Y range for better visualization
            double min_y = *std::min_element(y_plot.begin(), y_plot.end());
            double max_y = *std::max_element(y_plot.begin(), y_plot.end());
            double y_range = max_y - min_y;
            if (y_range < 0.1) y_range = 0.1; // Avoid zero range
            min_y -= y_range * 0.1; // Add padding
            max_y += y_range * 0.1;
            
            // Ensure we show y=0 if it's in range
            if (min_y < 0 && max_y > 0) {
                // Keep as is
            } else if (min_y >= 0) {
                min_y = -y_range * 0.1;
            } else {
                max_y = y_range * 0.1;
            }
            
            // Create plot
            if (ImPlot::BeginPlot("Integration Area", ImVec2(600, 400), ImPlotFlags_Crosshairs)) {
                ImPlot::SetupAxes("x", "f(x)", ImPlotAxisFlags_AutoFit, ImPlotAxisFlags_AutoFit);
                ImPlot::SetupAxisLimits(ImAxis_X1, a, b, ImPlotCond_Always);
                ImPlot::SetupAxisLimits(ImAxis_Y1, min_y, max_y, ImPlotCond_Always);
                
                // Fill area under curve first (so it appears behind the line)
                ImPlot::PushStyleVar(ImPlotStyleVar_FillAlpha, 0.3f);
                ImPlot::PlotShaded("Integration Area", x_plot.data(), y_plot.data(), plot_points, 0.0);
                ImPlot::PopStyleVar();
                
                // Plot the function curve on top
                ImPlot::PlotLine("Function", x_plot.data(), y_plot.data(), plot_points);
                
                // Plot integration points
                ImPlot::SetNextMarkerStyle(ImPlotMarker_Circle, 5.0f, ImVec4(1, 1, 0, 1), 2.0f);
                ImPlot::PlotScatter("Sample Points", last_result.xValues.data(), last_result.yValues.data(), last_result.xValues.size());
                
                // Draw y=0 reference line
                double zero_line_x[2] = {a, b};
                double zero_line_y[2] = {0, 0};
                ImPlot::SetNextLineStyle(ImVec4(0.5f, 0.5f, 0.5f, 0.5f), 1.0f);
                ImPlot::PlotLine("y=0", zero_line_x, zero_line_y, 2);
                
                ImPlot::EndPlot();
            }
            
            ImGui::End();
        }

        // Rendering
        ImGui::Render();
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);
        glViewport(0, 0, display_w, display_h);
        glClearColor(0.45f, 0.55f, 0.60f, 1.00f);
        glClear(GL_COLOR_BUFFER_BIT);
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        glfwSwapBuffers(window);
    }

    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImPlot::DestroyContext();
    ImGui::DestroyContext();

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}

