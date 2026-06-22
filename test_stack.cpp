#include "Stack.h"
#include "Person.h"
#include "test_utils.h"
#include <cassert>
#include <iostream>
#include <string>

// ----------------------------------------------------------------------
// Вспомогательная функция проверки содержимого стека
// ----------------------------------------------------------------------
template<typename T>
bool checkStackContent(const Stack<T>& stack, std::initializer_list<T> expected) {
    if (stack.Size() != expected.size()) return false;
    int i = 0;
    for (const T& val : expected) {
        if (stack[i] != val) return false;
        ++i;
    }
    return true;
}

// ----------------------------------------------------------------------
// 1. Базовые операции
// ----------------------------------------------------------------------
void test_stack_basic() {
    Stack<int> s;
    assert(s.IsEmpty());
    assert(s.Size() == 0);

    s.Push(10);
    s.Push(20);
    s.Push(30);
    assert(!s.IsEmpty());
    assert(s.Size() == 3);
    assert(s.Top() == 30);
    assert(s.Pop() == 30);
    assert(s.Size() == 2);
    assert(s.Top() == 20);
    assert(checkStackContent(s, { 10, 20 }));

    s.Clear();
    assert(s.IsEmpty());
    assert(s.Size() == 0);
    std::cout << "[OK] test_stack_basic\n";
}

// ----------------------------------------------------------------------
// 2. Граничные ситуации
// ----------------------------------------------------------------------
void test_stack_boundary() {
    Stack<int> s;
    // один элемент
    s.Push(5);
    assert(s.Top() == 5);
    assert(s.Pop() == 5);
    assert(s.IsEmpty());

    // много элементов
    const int N = 1000;
    for (int i = 0; i < N; ++i) s.Push(i);
    assert(s.Size() == static_cast<size_t>(N));
    for (int i = N - 1; i >= 0; --i) {
        assert(s.Top() == i);
        assert(s.Pop() == i);
    }
    assert(s.IsEmpty());

    std::cout << "[OK] test_stack_boundary\n";
}

// ----------------------------------------------------------------------
// 3. Исключения
// ----------------------------------------------------------------------
void test_stack_exceptions() {
    Stack<int> s;
    ASSERT_THROW(s.Pop(), std::out_of_range);
    ASSERT_THROW(s.Top(), std::out_of_range);

    s.Push(1);
    assert(s.Top() == 1);
    assert(s.Pop() == 1);
    ASSERT_THROW(s.Pop(), std::out_of_range);
    ASSERT_THROW(s.Top(), std::out_of_range);

    // Subsequence с некорректными индексами
    Stack<int> s2({ 10,20,30 });
    ASSERT_THROW(s2.Subsequence(-1, 2), std::out_of_range);
    ASSERT_THROW(s2.Subsequence(2, 1), std::out_of_range);
    ASSERT_THROW(s2.Subsequence(1, 4), std::out_of_range);

    std::cout << "[OK] test_stack_exceptions\n";
}

// ----------------------------------------------------------------------
// 4. Копирование и перемещение
// ----------------------------------------------------------------------
void test_stack_copy_move() {
    Stack<int> s1({ 1,2,3 });
    Stack<int> s2(s1);
    assert(checkStackContent(s2, { 1,2,3 }));
    s2.Push(4);
    assert(checkStackContent(s1, { 1,2,3 }));
    assert(checkStackContent(s2, { 1,2,3,4 }));

    Stack<int> s3(std::move(s2));
    assert(checkStackContent(s3, { 1,2,3,4 }));
    assert(s2.IsEmpty());

    Stack<int> s4;
    s4 = s1;
    assert(checkStackContent(s4, { 1,2,3 }));
    s4.Push(5);
    assert(checkStackContent(s1, { 1,2,3 }));

    Stack<int> s5;
    s5 = std::move(s4);
    assert(checkStackContent(s5, { 1,2,3,5 }));
    assert(s4.IsEmpty());

    // присваивание самому себе
    s1 = s1;
    assert(checkStackContent(s1, { 1,2,3 }));
    s1 = std::move(s1);
    assert(checkStackContent(s1, { 1,2,3 }));

    std::cout << "[OK] test_stack_copy_move\n";
}

// ----------------------------------------------------------------------
// 5. Concat
// ----------------------------------------------------------------------
void test_stack_concat() {
    Stack<int> s1({1,2,3});
    Stack<int> s2({ 4,5 });
    auto* s3 = s1.Concat(s2);
    assert(checkStackContent(*s3, { 1,2,3,4,5 }));
    delete s3;

    Stack<int> empty;
    auto* s4 = s1.Concat(empty);
    assert(checkStackContent(*s4, { 1,2,3 }));
    delete s4;

    auto* s5 = empty.Concat(s1);
    assert(checkStackContent(*s5, { 1,2,3 }));
    delete s5;

    // исходные не изменились
    assert(checkStackContent(s1, { 1,2,3 }));
    assert(checkStackContent(s2, { 4,5 }));

    std::cout << "[OK] test_stack_concat\n";
}

// ----------------------------------------------------------------------
// 6. Subsequence
// ----------------------------------------------------------------------
void test_stack_subsequence() {
    Stack<int> s({ 10,20,30,40,50 });
    auto* sub = s.Subsequence(1, 4);
    assert(checkStackContent(*sub, { 20,30,40 }));
    delete sub;

    auto* full = s.Subsequence(0, 5);
    assert(checkStackContent(*full, { 10,20,30,40,50 }));
    delete full;

    auto* empty = s.Subsequence(2, 2);
    assert(empty->Size() == 0);
    delete empty;

    auto* single = s.Subsequence(3, 4);
    assert(checkStackContent(*single, { 40 }));
    delete single;

    std::cout << "[OK] test_stack_subsequence\n";
}

// ----------------------------------------------------------------------
// 7. IndexOfSubsequence
// ----------------------------------------------------------------------
void test_stack_index_of_subsequence() {
    Stack<int> s({ 1,2,3,1,2,3,4 });
    Stack<int> pat1({ 1,2 });
    assert(s.IndexOfSubsequence(pat1) == 0);

    Stack<int> pat2({ 3,4 });
    assert(s.IndexOfSubsequence(pat2) == 5);

    Stack<int> pat3({ 5 });
    assert(s.IndexOfSubsequence(pat3) == -1);

    Stack<int> emptyPat;
    assert(s.IndexOfSubsequence(emptyPat) == 0);

    // паттерн длиннее
    Stack<int> longPat({ 1,2,3,4,5,6 });
    assert(s.IndexOfSubsequence(longPat) == -1);

    // пустой стек
    Stack<int> empty;
    assert(empty.IndexOfSubsequence(pat1) == -1);
    assert(empty.IndexOfSubsequence(emptyPat) == 0);

    std::cout << "[OK] test_stack_index_of_subsequence\n";
}

// ----------------------------------------------------------------------
// 8. Map, Where, Reduce
// ----------------------------------------------------------------------
void test_stack_map_where_reduce() {
    Stack<int> s({ 1,2,3,4,5 });

    auto* mapped = s.Map([](int x) { return x * 2; });
    assert(checkStackContent(*mapped, { 2,4,6,8,10 }));
    delete mapped;

    auto* filtered = s.Where([](int x) { return x % 2 == 0; });
    assert(checkStackContent(*filtered, { 2,4 }));
    delete filtered;

    auto* all = s.Where([](int) { return true; });
    assert(checkStackContent(*all, { 1,2,3,4,5 }));
    delete all;

    int sum = s.Reduce([](int a, int b) { return a + b; }, 0);
    assert(sum == 15);

    int sum10 = s.Reduce([](int a, int b) { return a + b; }, 10);
    assert(sum10 == 25);

    int prod = s.Reduce([](int a, int b) { return a * b; }, 1);
    assert(prod == 120);

    Stack<int> empty;
    int emptySum = empty.Reduce([](int a, int b) { return a + b; }, 100);
    assert(emptySum == 100);

    std::cout << "[OK] test_stack_map_where_reduce\n";
}

// ----------------------------------------------------------------------
// 9. Тесты с разными типами
// ----------------------------------------------------------------------
void test_stack_with_string() {
    Stack<std::string> s;
    s.Push("first");
    s.Push("second");
    assert(s.Top() == "second");
    s.Pop();
    assert(s.Top() == "first");

    auto* mapped = s.Map([](std::string x) { return x + "_suffix"; });
    assert(mapped->Size() == 1);
    assert((*mapped)[0] == "first_suffix");
    delete mapped;
}

void test_stack_with_person() {
    Person alice("Alice", 1);
    Person bob("Bob", 2);
    Stack<Person> s;
    s.Push(alice);
    s.Push(bob);
    assert(s.Top() == bob);
    s.Pop();
    assert(s.Top() == alice);
}

// ----------------------------------------------------------------------
// Запуск всех тестов стека
// ----------------------------------------------------------------------
void run_stack_tests() {
    std::cout << "\n========== Stack Tests ==========\n";
    test_stack_basic();
    test_stack_boundary();
    test_stack_exceptions();
    test_stack_copy_move();
    test_stack_concat();
    test_stack_subsequence();
    test_stack_index_of_subsequence();
    test_stack_map_where_reduce();
    test_stack_with_string();
    test_stack_with_person();
    std::cout << "========== Stack Tests Finished ==========\n";
}