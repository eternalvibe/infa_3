#include "Queue.h"
#include "Person.h"
#include "test_utils.h"
#include <cassert>
#include <iostream>
#include <string>

// ----------------------------------------------------------------------
// Вспомогательная функция проверки содержимого очереди
// ----------------------------------------------------------------------
template<typename T>
bool checkQueueContent(const Queue<T>& q, std::initializer_list<T> expected) {
    if (q.Size() != expected.size()) return false;
    int i = 0;
    for (const T& val : expected) {
        if (q[i] != val) return false;
        ++i;
    }
    return true;
}

// ----------------------------------------------------------------------
// 1. Базовые операции
// ----------------------------------------------------------------------
void test_queue_basic() {
    Queue<int> q;
    assert(q.IsEmpty());
    assert(q.Size() == 0);

    q.Enqueue(10);
    q.Enqueue(20);
    q.Enqueue(30);
    assert(!q.IsEmpty());
    assert(q.Size() == 3);
    assert(q.Front() == 10);
    assert(q.Back() == 30);
    assert(q.Dequeue() == 10);
    assert(q.Size() == 2);
    assert(q.Front() == 20);
    assert(checkQueueContent(q, { 20, 30 }));

    q.Clear();
    assert(q.IsEmpty());
    assert(q.Size() == 0);
    std::cout << "[OK] test_queue_basic\n";
}

// ----------------------------------------------------------------------
// 2. Граничные ситуации
// ----------------------------------------------------------------------
void test_queue_boundary() {
    Queue<int> q;
    q.Enqueue(5);
    assert(q.Front() == 5 && q.Back() == 5);
    assert(q.Dequeue() == 5);
    assert(q.IsEmpty());

    const int N = 1000;
    for (int i = 0; i < N; ++i) q.Enqueue(i);
    assert(q.Size() == static_cast<size_t>(N));
    for (int i = 0; i < N; ++i) {
        assert(q.Front() == i);
        assert(q.Dequeue() == i);
    }
    assert(q.IsEmpty());

    std::cout << "[OK] test_queue_boundary\n";
}

// ----------------------------------------------------------------------
// 3. Исключения
// ----------------------------------------------------------------------
void test_queue_exceptions() {
    Queue<int> q;
    ASSERT_THROW(q.Dequeue(), std::out_of_range);
    ASSERT_THROW(q.Front(), std::out_of_range);
    ASSERT_THROW(q.Back(), std::out_of_range);

    q.Enqueue(1);
    assert(q.Front() == 1);
    q.Dequeue();
    ASSERT_THROW(q.Dequeue(), std::out_of_range);
    ASSERT_THROW(q.Front(), std::out_of_range);

    Queue<int> q2({ 10,20,30 });
    ASSERT_THROW(q2.Subsequence(-1, 2), std::out_of_range);
    ASSERT_THROW(q2.Subsequence(2, 1), std::out_of_range);
    ASSERT_THROW(q2.Subsequence(1, 4), std::out_of_range);

    std::cout << "[OK] test_queue_exceptions\n";
}

// ----------------------------------------------------------------------
// 4. Копирование и перемещение
// ----------------------------------------------------------------------
void test_queue_copy_move() {
    Queue<int> q1({ 1,2,3 });
    Queue<int> q2(q1);
    assert(checkQueueContent(q2, { 1,2,3 }));
    q2.Enqueue(4);
    assert(checkQueueContent(q1, { 1,2,3 }));
    assert(checkQueueContent(q2, { 1,2,3,4 }));

    Queue<int> q3(std::move(q2));
    assert(checkQueueContent(q3, { 1,2,3,4 }));
    assert(q2.IsEmpty());

    Queue<int> q4;
    q4 = q1;
    assert(checkQueueContent(q4, { 1,2,3 }));
    q4.Enqueue(5);
    assert(checkQueueContent(q1, { 1,2,3 }));

    Queue<int> q5;
    q5 = std::move(q4);
    assert(checkQueueContent(q5, { 1,2,3,5 }));
    assert(q4.IsEmpty());

    q1 = q1;
    assert(checkQueueContent(q1, { 1,2,3 }));
    q1 = std::move(q1);
    assert(checkQueueContent(q1, { 1,2,3 }));

    std::cout << "[OK] test_queue_copy_move\n";
}

// ----------------------------------------------------------------------
// 5. Concat
// ----------------------------------------------------------------------
void test_queue_concat() {
    Queue<int> q1({ 1,2,3 });
    Queue<int> q2({ 4,5 });
    auto* q3 = q1.Concat(q2);
    assert(checkQueueContent(*q3, { 1,2,3,4,5 }));
    delete q3;

    Queue<int> empty;
    auto* q4 = q1.Concat(empty);
    assert(checkQueueContent(*q4, { 1,2,3 }));
    delete q4;

    auto* q5 = empty.Concat(q1);
    assert(checkQueueContent(*q5, { 1,2,3 }));
    delete q5;

    assert(checkQueueContent(q1, { 1,2,3 }));
    assert(checkQueueContent(q2, { 4,5 }));

    std::cout << "[OK] test_queue_concat\n";
}

// ----------------------------------------------------------------------
// 6. Subsequence
// ----------------------------------------------------------------------
void test_queue_subsequence() {
    Queue<int> q({ 10,20,30,40,50 });
    auto* sub = q.Subsequence(1, 4);
    assert(checkQueueContent(*sub, { 20,30,40 }));
    delete sub;

    auto* full = q.Subsequence(0, 5);
    assert(checkQueueContent(*full, { 10,20,30,40,50 }));
    delete full;

    auto* empty = q.Subsequence(2, 2);
    assert(empty->Size() == 0);
    delete empty;

    auto* single = q.Subsequence(3, 4);
    assert(checkQueueContent(*single, { 40 }));
    delete single;

    std::cout << "[OK] test_queue_subsequence\n";
}

// ----------------------------------------------------------------------
// 7. IndexOfSubsequence
// ----------------------------------------------------------------------
void test_queue_index_of_subsequence() {
    Queue<int> q({ 1,2,3,1,2,3,4 });
    Queue<int> pat1({ 1,2 });
    assert(q.IndexOfSubsequence(pat1) == 0);

    Queue<int> pat2({ 3,4 });
    assert(q.IndexOfSubsequence(pat2) == 5);

    Queue<int> pat3({ 5 });
    assert(q.IndexOfSubsequence(pat3) == -1);

    Queue<int> emptyPat;
    assert(q.IndexOfSubsequence(emptyPat) == 0);

    Queue<int> longPat({ 1,2,3,4,5 });
    assert(q.IndexOfSubsequence(longPat) == -1);

    Queue<int> empty;
    assert(empty.IndexOfSubsequence(pat1) == -1);
    assert(empty.IndexOfSubsequence(emptyPat) == 0);

    std::cout << "[OK] test_queue_index_of_subsequence\n";
}

// ----------------------------------------------------------------------
// 8. Split
// ----------------------------------------------------------------------
void test_queue_split() {
    Queue<int> q({ 1,2,3,4,5,6 });
    auto [even, odd] = q.Split([](int x) { return x % 2 == 0; });
    assert(checkQueueContent(*even, { 2,4,6 }));
    assert(checkQueueContent(*odd, { 1,3,5 }));
    delete even; delete odd;

    auto [allTrue, none] = q.Split([](int x) { return x > 0; });
    assert(checkQueueContent(*allTrue, { 1,2,3,4,5,6 }));
    assert(none->Size() == 0);
    delete allTrue; delete none;

    Queue<int> empty;
    auto [e1, e2] = empty.Split([](int) { return true; });
    assert(e1->Size() == 0 && e2->Size() == 0);
    delete e1; delete e2;

    std::cout << "[OK] test_queue_split\n";
}

// ----------------------------------------------------------------------
// 9. Map, Where, Reduce
// ----------------------------------------------------------------------
void test_queue_map_where_reduce() {
    Queue<int> q({ 1,2,3,4,5 });

    auto* mapped = q.Map([](int x) { return x * 2; });
    assert(checkQueueContent(*mapped, { 2,4,6,8,10 }));
    delete mapped;

    auto* filtered = q.Where([](int x) { return x % 2 == 0; });
    assert(checkQueueContent(*filtered, { 2,4 }));
    delete filtered;

    auto* all = q.Where([](int) { return true; });
    assert(checkQueueContent(*all, { 1,2,3,4,5 }));
    delete all;

    int sum = q.Reduce([](int a, int b) { return a + b; }, 0);
    assert(sum == 15);
    int prod = q.Reduce([](int a, int b) { return a * b; }, 1);
    assert(prod == 120);

    Queue<int> empty;
    int emptySum = empty.Reduce([](int a, int b) { return a + b; }, 100);
    assert(emptySum == 100);

    std::cout << "[OK] test_queue_map_where_reduce\n";
}

// ----------------------------------------------------------------------
// 10. Тесты с разными типами
// ----------------------------------------------------------------------
void test_queue_with_string() {
    Queue<std::string> q;
    q.Enqueue("first");
    q.Enqueue("second");
    assert(q.Front() == "first");
    assert(q.Back() == "second");
    q.Dequeue();
    assert(q.Front() == "second");

    auto* mapped = q.Map([](std::string x) { return x + "_suffix"; });
    assert(mapped->Size() == 1);
    assert((*mapped)[0] == "second_suffix");
    delete mapped;
}
void test_queue_with_person() {
    Person alice("Alice", 1);
    Person bob("Bob", 2);
    Queue<Person> q;
    q.Enqueue(alice);
    q.Enqueue(bob);
    assert(q.Front() == alice);
    assert(q.Back() == bob);
}

// ----------------------------------------------------------------------
// Запуск всех тестов очереди
// ----------------------------------------------------------------------
void run_queue_tests() {
    std::cout << "\n========== Queue Tests ==========\n";
    test_queue_basic();
    test_queue_boundary();
    test_queue_exceptions();
    test_queue_copy_move();
    test_queue_concat();
    test_queue_subsequence();
    test_queue_index_of_subsequence();
    test_queue_split();
    test_queue_map_where_reduce();
    test_queue_with_string();
    test_queue_with_person();
    std::cout << "========== Queue Tests Finished ==========\n";
}