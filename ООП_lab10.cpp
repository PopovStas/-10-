// ООП_lab10.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include "triangle.h"
#include <iostream>

void demonstrateTriangles() {
    std::cout << " Demonstration of the triangle hierarchy \n\n";

    std::cout << "1. Triangle by three vertices:\n";
    TriangleByVertices tri1(Point(0, 0), Point(4, 0), Point(0, 3));
    tri1.printInfo();

    std::cout << "\nСередні лінії:\n";
    std::cout << "Parallel to the side a: " << tri1.middleLineParallelToA() << "\n";
    std::cout << "Parallel to the side b: " << tri1.middleLineParallelToB() << "\n";
    std::cout << "Parallel to the side c: " << tri1.middleLineParallelToC() << "\n";

    std::cout << "\n\n2. Triangle on three sides:\n";
    TriangleBySides tri2(3, 4, 5);
    tri2.printInfo();

    std::cout << "\n\n3. Triangle by medians:\n";
    try {
        TriangleByMedians tri3(3, 4, 5);
        tri3.printInfo();
    }
    catch (const std::exception& e) {
        std::cout << "Error: " << e.what() << "\n";
    }

    std::cout << "\n\n4. Right triangle:\n";
    RightTriangle tri4(3, 4);
    tri4.printInfo();

    std::cout << "\n\n5. Demonstration of polymorphism:\n";

    Triangle* triangle1 = new TriangleByVertices(Point(0, 0), Point(3, 0), Point(0, 4));
    Triangle* triangle2 = new TriangleBySides(5, 12, 13);
    Triangle* triangle3 = new RightTriangle(6, 8);

    Triangle* triangles[3] = { triangle1, triangle2, triangle3 };

    for (int i = 0; i < 3; ++i) {
        std::cout << "\nTriangle " << i + 1 << ":\n";
        triangles[i]->printInfo();
        std::cout << "Median to side A: " << triangles[i]->medianToSideA() << "\n";
        std::cout << "The middle line is parallel B: " << triangles[i]->middleLineParallelToB() << "\n";
    }

    for (int i = 0; i < 3; ++i) {
        delete triangles[i];
    }
}

int main() {
    try {
        demonstrateTriangles();
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
