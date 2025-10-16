#include "Stack.h"
#include "Vector.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

// 计算柱状图中最大矩形的面积（单调栈解法）
int largestRectangleArea(Vector<int>& heights) {
    Stack<int> monoStack; // 单调栈，存储柱子的索引，保证高度递增
    int maxArea = 0;
    int n = heights.size();

    // 遍历每个柱子，包括一个额外的“哨兵”柱子（索引n，高度0）
    for (int i = 0; i <= n; ++i) {
        // 当栈不为空，且当前柱子高度小于栈顶柱子高度时，计算栈顶柱子的最大矩形
        while (!monoStack.empty() && (i == n || heights[i] < heights[monoStack.top()])) {
            int height = heights[monoStack.top()]; // 栈顶柱子的高度
            monoStack.pop(); // 弹出栈顶元素

            // 计算宽度：左边界为新的栈顶（若栈空则左边界为-1）
            int width = monoStack.empty() ? i : (i - monoStack.top() - 1);
            maxArea = max(maxArea, height * width); // 更新最大面积
        }
        monoStack.push(i); // 将当前柱子索引压入栈
    }
    return maxArea;
}

// 生成随机高度数组用于测试
Vector<int> generateRandomHeights(int size) {
    Vector<int> heights;
    for (int i = 0; i < size; ++i) {
        heights.push_back(rand() % 100 + 1); // 生成1到100的随机高度
    }
    return heights;
}

// 打印高度数组（只打印前10个元素，避免过长）
void printHeights(Vector<int>& heights) {
    cout << "Heights: [";
    int printCount = min(10, (int)heights.size());
    for (int i = 0; i < printCount; ++i) {
        cout << heights[i];
        if (i < printCount - 1) cout << ", ";
    }
    if (heights.size() > 10) cout << ", ...";
    cout << "] (Total " << heights.size() << " elements)" << endl;
}

int main() {
    srand((unsigned int)time(NULL)); // 初始化随机数种子

    cout << "=== Experiment 3: Largest Rectangle in Histogram ===" << endl << endl;

    // 测试用例1：题目示例
    Vector<int> example1;
    int ex1[] = {2, 1, 5, 6, 2, 3};
    for (int num : ex1) example1.push_back(num);
    cout << "Test Case 1 (Example):" << endl;
    printHeights(example1);
    cout << "Largest Rectangle Area: " << largestRectangleArea(example1) << endl << endl;

    // 测试用例2：简单情况
    Vector<int> example2;
    int ex2[] = {2, 4};
    for (int num : ex2) example2.push_back(num);
    cout << "Test Case 2 (Simple):" << endl;
    printHeights(example2);
    cout << "Largest Rectangle Area: " << largestRectangleArea(example2) << endl << endl;

    // 随机测试用例
    cout << "=== Random Test Cases ===" << endl;
    for (int i = 0; i < 3; ++i) {
        int size = rand() % 20 + 5; // 生成5到24个柱子
        Vector<int> randomHeights = generateRandomHeights(size);
        cout << "Test Case " << (i + 3) << ":" << endl;
        printHeights(randomHeights);
        cout << "Largest Rectangle Area: " << largestRectangleArea(randomHeights) << endl << endl;
    }

    return 0;
}