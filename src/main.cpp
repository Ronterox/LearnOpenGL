#include <fstream>
#include <iterator>
#include <string>
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <iostream>

#define LOG(x) std::cout << x << std::endl
#define LOGE(x) std::cout << "ERROR: " << x << std::endl
#define WIDTH 800
#define HEIGHT 600

void framebuffer_size_callback([[maybe_unused]] GLFWwindow *window, int width, int height) {
	glViewport(0, 0, width, height);
}

std::string readfile(const char *path) {
	std::ifstream file(path);
	if (!file.is_open()) {
		LOGE("Failed to open path: " << path);
		return "";
	}
	return std::string((std::istreambuf_iterator<char>(file)), (std::istreambuf_iterator<char>()));
}

unsigned int createShader(const char *path, GLenum shaderType) {
	const std::string content = readfile(path);
	const char *shaderSource = content.c_str();

	unsigned int shader = glCreateShader(shaderType);
	glad_glShaderSource(shader, 1, &shaderSource, NULL);
	glad_glCompileShader(shader);

	int success;
	char infoLog[512];
	glad_glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

	if (!success) {
		glad_glGetShaderInfoLog(shader, 512, NULL, infoLog);
		const char *shaderTypeName;
		switch (shaderType) {
		case GL_VERTEX_SHADER:
			shaderTypeName = "vertex";
			break;
		case GL_FRAGMENT_SHADER:
			shaderTypeName = "fragment";
			break;
		default:
			shaderTypeName = "unknown";
			break;
		}
		LOGE("Failed to compile " << shaderTypeName << " shader: " << infoLog);
	}

	return shader;
}

int main() {
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow *window = glfwCreateWindow(WIDTH, HEIGHT, "Geemu", NULL, NULL);
	if (window == NULL) {
		LOG("Failed to create GLFW window");
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		LOG("Failed to initialize GLAD");
		return -1;
	}

	glViewport(0, 0, WIDTH, HEIGHT);

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	const float triangle[] = {
		-0.5f, -0.5f, 0.0f, // Row 1
		0.5f,  -0.5f, 0.0f, // Row 2
		0.0f,  0.5f,  0.0f, // Row 3
	};

	unsigned int VBO;
	glGenBuffers(1, &VBO);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(triangle), triangle, GL_STATIC_DRAW);

	unsigned int vertexShader = createShader("shaders/basic.vert", GL_VERTEX_SHADER);
	unsigned int fragmentShader = createShader("shaders/basic.frag", GL_FRAGMENT_SHADER);
	unsigned int shaderProgram = glCreateProgram();

	glad_glAttachShader(shaderProgram, vertexShader);
	glad_glAttachShader(shaderProgram, fragmentShader);
	glad_glLinkProgram(shaderProgram);

	int success;
	char infoLog[512];
	glad_glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);

	if (!success) {
		glad_glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
		LOGE("Failed to link shader program: " << infoLog);
	}

	glad_glUseProgram(shaderProgram);
	glad_glDeleteShader(vertexShader);
	glad_glDeleteShader(fragmentShader);

	while (!glfwWindowShouldClose(window)) {
		if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) glfwSetWindowShouldClose(window, true);

		glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glfwTerminate();
	return 0;
}
