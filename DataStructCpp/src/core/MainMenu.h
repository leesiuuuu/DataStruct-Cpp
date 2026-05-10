#pragma once

enum class Category
{
    None,
    Sort,
    DataStructure,
    Search,
    Pathfinding
};

class MainMenu
{
public:
    void Render();                  // ImGui로 메뉴 그리기
    Category GetSelected() const;

private:
    Category m_selected = Category::None;
};