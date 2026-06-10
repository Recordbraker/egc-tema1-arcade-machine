#include "lab_m1/Tema1/editor.h"

#include <algorithm>
#include <iostream>
#include <queue>
#include <utility>

#include "lab_m1/Tema1/transform2D.h"

#include "lab_m1/Tema1/object2D.h"

namespace
{
	struct EditorLayout
	{
		float gridOriginX;
		float gridOriginY;
		float cellX;
		float cellY;
		float triesX0;
		float triesY;
		float triesStep;
		float startX;
		float startY;
	};

	static EditorLayout ComputeLayout(const glm::ivec2& resolution, float blockAreaSize, float triesSize)
	{
		EditorLayout l{};

		const float margin = std::max(10.0f, resolution.y *0.02f);

		l.gridOriginX = blockAreaSize + margin;
		l.gridOriginY = margin;

		const float availableW = std::max(1.0f, (float)resolution.x - l.gridOriginX - margin);
		const float availableH = std::max(1.0f, (float)resolution.y - l.gridOriginY - (triesSize + margin *2));

		const float cell = std::max(10.0f, std::min(availableW /17.0f, availableH /9.0f));

		l.cellX = cell;
		l.cellY = cell;

		l.triesX0 = l.gridOriginX;
		l.triesY = (float)resolution.y - triesSize - margin;
		l.triesStep = triesSize + margin;

		l.startX = l.triesX0 +10.0f * l.triesStep;
		l.startY = l.triesY;

		return l;
	}
}

editor::editor(m1::Tema1* t) : tema1(t) {
}

void editor::InitEditor() {
	glm::ivec2 resolution = tema1->GetWindow()->GetResolution(true);

	blockAreaSize = resolution.y /4.0f;

	triesSize = std::max(40.0f, resolution.y /14.0f);

	const EditorLayout layout = ComputeLayout(resolution, blockAreaSize, triesSize);

	const float gap = std::max(2.0f, layout.cellX *0.08f);

	squareSide = std::max(4.0f, layout.cellX - gap);

	translateX = layout.cellX;
	translateY = layout.cellY;

	blockSize = squareSide;

	tries =10;
	gameCanStart = false;
	isDragging = false;

	blockPosition = glm::vec2(blockAreaSize /2 - blockSize /2, blockAreaSize /2 - blockSize /2);

	gameStarted = false;

	for (int i =0; i <9; i++) {
		for (int j =0; j <17; j++) {
			blocks[i][j] =0;
		}
	}

	glm::vec3 corner = glm::vec3(0,0,0);

	Mesh* grid = object2D1::CreateSquare("grid", corner, squareSide, glm::vec3(0,0,1), true);
	tema1->AddMeshToList_Editor(grid);

	Mesh* blockArea = object2D1::CreateSquare("blockArea", corner, blockAreaSize, glm::vec3(1,0,0));
	tema1->AddMeshToList_Editor(blockArea);

	Mesh* solidBlock = object2D1::CreateSquare("solidBlock", glm::vec3(0,0,10), blockSize, glm::vec3(0.5,0.5,0.5), true);
	tema1->AddMeshToList_Editor(solidBlock);

	Mesh* engineBlock = object2D1::CreateEngine("engineBlock", corner, blockSize, true);
	tema1->AddMeshToList_Editor(engineBlock);

	Mesh* triesBlock = object2D1::CreateSquare("triesBlock", corner, triesSize, glm::vec3(0,1,0), true);
	tema1->AddMeshToList_Editor(triesBlock);

	Mesh* startButtonGreen = object2D1::CreateStartButton("startButtonGreen", corner, triesSize, glm::vec3(0,1,0), true);
	tema1->AddMeshToList_Editor(startButtonGreen);

	Mesh* startButtonRed = object2D1::CreateStartButton("startButtonRed", corner, triesSize, glm::vec3(1,0,0), true);
	tema1->AddMeshToList_Editor(startButtonRed);
}

void editor::StartEditor() {
	const glm::ivec2 resolution = tema1->GetWindow()->GetResolution(true);
	const EditorLayout layout = ComputeLayout(resolution, blockAreaSize, triesSize);

	for (int i =0; i <9; i++) {
		for (int j =0; j <17; j++) {
			modelMatrix = glm::mat3(1);
			const float x = layout.gridOriginX + j * layout.cellX;
			const float y = layout.gridOriginY + i * layout.cellY;

			if (blocks[i][j] ==1) {
				modelMatrix *= transform2D::Translate(x, y);
				tema1->RenderMesh2D_Editor("solidBlock", "VertexColor", modelMatrix);
			}
			else {
				modelMatrix *= transform2D::Translate(x, y);
				tema1->RenderMesh2D_Editor("grid", "VertexColor", modelMatrix);
			}
		}
	}

	for (int i =0; i <4; i++) {
		modelMatrix = glm::mat3(1);
		modelMatrix *= transform2D::Translate(0, i * blockAreaSize);
		tema1->RenderMesh2D_Editor("blockArea", "VertexColor", modelMatrix);
	}

	modelMatrix = glm::mat3(1);
	modelMatrix *= transform2D::Translate(blockAreaSize /2 - blockSize /2, blockAreaSize /2 - blockSize /2);
	tema1->RenderMesh2D_Editor("solidBlock", "VertexColor", modelMatrix);

	if (isDragging) {
		modelMatrix = glm::mat3(1);
		modelMatrix *= transform2D::Translate(blockPosition.x, blockPosition.y);
		tema1->RenderMesh2D_Editor("solidBlock", "VertexColor", modelMatrix);
	}

	modelMatrix = glm::mat3(1);
	modelMatrix *= transform2D::Translate(blockAreaSize /2 - blockSize /2, blockAreaSize + blockAreaSize /2 - blockSize /2);
	tema1->RenderMesh2D_Editor("engineBlock", "VertexColor", modelMatrix);

	for (int i =0; i < tries; i++) {
		modelMatrix = glm::mat3(1);
		modelMatrix *= transform2D::Translate(layout.triesX0 + i * layout.triesStep, layout.triesY);
		tema1->RenderMesh2D_Editor("triesBlock", "VertexColor", modelMatrix);
	}

	gameCanStart = VerifyConstrains();

	modelMatrix = glm::mat3(1);
	modelMatrix *= transform2D::Translate(layout.startX, layout.startY);
	if (gameCanStart) {
		tema1->RenderMesh2D_Editor("startButtonGreen", "VertexColor", modelMatrix);
	}
	else {
		tema1->RenderMesh2D_Editor("startButtonRed", "VertexColor", modelMatrix);
	}
}

bool editor::isConex() {
	int n =9;
	int m =17;
	bool visited[9][17];

	int dirs[4][2] = { {0,1},{1,0},{0,-1},{-1,0} };

	for (int i =0; i < n; i++)
		for (int j =0; j < m; j++)
			visited[i][j] = false;

	int startX = -1, startY = -1;
	for (int i =0; i < n; i++) {
		for (int j =0; j < m; j++) {
			if (blocks[i][j] ==1) {
				startX = i;
				startY = j;
				break;
			}
		}
		if (startX != -1) break;
	}

	if (startX == -1) return false;

	std::queue<std::pair<int, int>> q;
	q.push(std::make_pair(startX, startY));
	visited[startX][startY] = true;

	while (!q.empty()) {
		std::pair<int, int> cell = q.front();
		q.pop();

		int x = cell.first;
		int y = cell.second;

		for (int k =0; k <4; k++) {
			int nx = x + dirs[k][0];
			int ny = y + dirs[k][1];
			if (nx >=0 && nx < n && ny >=0 && ny < m && blocks[nx][ny] !=0 && !visited[nx][ny]) {
				visited[nx][ny] = true;
				q.push(std::make_pair(nx, ny));
			}
		}
	}

	for (int i =0; i < n; i++) {
		for (int j =0; j < m; j++) {
			if (blocks[i][j] !=0 && !visited[i][j])
				return false;
		}
	}

	return true;
}

bool editor::VerifyConstrains() {
	if (tries < 0) {
		return false;
	}

	if (!isConex())
		return false;

	int leftMargin = 16;
	int rightMargin = 0;
	int bottomMargin = 8;
	int topMargin = 0;

	for (int i = 0; i < 9; i++) {
		for (int j = 0; j < 17; j++) {
			if (blocks[i][j] != 0) {
				if (i < bottomMargin)
					bottomMargin = i;
				if (j + 1 > rightMargin)
					rightMargin = j + 1;
				if (i + 1 >= topMargin)
					topMargin = i + 1;
				if (j < leftMargin)
					leftMargin = j;
			}
		}
	}

	// std::cout << leftMargin << " " << rightMargin << " " << bottomMargin << " " << topMargin << std::endl;
	for (int i = leftMargin; i < rightMargin; i++) {
		if (blocks[topMargin - 1][i] == 0 || blocks[bottomMargin][i] == 0) {
			return false;
		}
	}

	for (int i = bottomMargin; i < topMargin; i++) {
		if (blocks[i][leftMargin] == 0 || blocks[i][rightMargin - 1] == 0) {
			return false;
		}
	}

	return true;
}

void editor::MouseMoveEditor(int mouseX, int mouseY) {
	glm::ivec2 resolution = tema1->GetWindow()->GetResolution(true);

	mousePos = glm::vec2((float)mouseX, (float)(resolution.y - mouseY));

	if (isDragging) {
		blockPosition.x = mousePos.x - blockSize /2;
		blockPosition.y = mousePos.y - blockSize /2;
	}
}

void editor::MouseBtnPressEditor(int mouseX, int mouseY, int button) {
	if (button == GLFW_MOUSE_BUTTON_RIGHT) {
		glm::ivec2 resolution = tema1->GetWindow()->GetResolution(true);
		glm::vec2 mouse = glm::vec2((float)mouseX, (float)(resolution.y - mouseY));
		const EditorLayout layout = ComputeLayout(resolution, blockAreaSize, triesSize);

		glm::vec2 pos = blockPosition;

		if (mouse.x >= pos.x && mouse.x <= pos.x + blockSize &&
			mouse.y >= pos.y && mouse.y <= pos.y + blockSize) {
			isDragging = true;
		}

		if (mouse.x >= layout.startX && mouse.y >= layout.startY &&
			mouse.x <= layout.startX + triesSize && mouse.y <= layout.startY + triesSize &&
			gameCanStart) {
			gameStarted = true;
		}
	}

	if (button ==2) {
		glm::ivec2 resolution = tema1->GetWindow()->GetResolution(true);
		glm::vec2 mouse = glm::vec2((float)mouseX, (float)(resolution.y - mouseY));
		const EditorLayout layout = ComputeLayout(resolution, blockAreaSize, triesSize);

		int x = (int)((mouse.x - layout.gridOriginX) / layout.cellX);
		int y = (int)((mouse.y - layout.gridOriginY) / layout.cellY);

		if (x >=0 && y >=0) {
			if (x <17 && y <9 && blocks[y][x] !=0) {
				blocks[y][x] =0;
				tries++;
			}
		}
	}
}

void editor::MouseBtnReleaseEditor(int mouseX, int mouseY, int button) {
	if (button == GLFW_MOUSE_BUTTON_RIGHT) {
		isDragging = false;

		glm::ivec2 resolution = tema1->GetWindow()->GetResolution(true);
		const EditorLayout layout = ComputeLayout(resolution, blockAreaSize, triesSize);

		int x = (int)((blockPosition.x + blockSize /2 - layout.gridOriginX) / layout.cellX);
		int y = (int)((blockPosition.y + blockSize /2 - layout.gridOriginY) / layout.cellY);

		if (x >=0 && y >=0) {
			if (x <17 && y <9 && blocks[y][x] ==0) {
				blocks[y][x] =1;
				tries--;
			}
		}

		blockPosition = glm::vec2(blockAreaSize /2 - blockSize /2, blockAreaSize /2 - blockSize /2);
	}
}

void editor::Reset()
{
	gameStarted = false;
	gameCanStart = false;
	isDragging = false;
	blockPosition = glm::vec2(blockAreaSize /2 - blockSize /2, blockAreaSize /2 - blockSize /2);
}