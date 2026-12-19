//=================================================
//====== ТЕСТЫ БИНАРНОГО ДЕРЕВА ПОИСКА (BST) ======
//=================================================
#include <gtest/gtest.h>        // Подключаем заголовок фреймворка (содержит объявления и макросы GoogleTest).
#include "BinarySearchTree.h"   // Подключаем интерфейс пользовательского класса.



//=================================================
// 1) ПОИСК В ПУСТОМ ДЕРЕВЕ
//=================================================
// TEST — макрос GoogleTest. (НЕ базовая функция C++)
// TestBinarySearchTree — название группы тестов.
// SearchInEmptyTree — название конкретного теста.
TEST(TestBinarySearchTree, SearchInEmptyTree) {
    // Создаём объект bst класса BinarySearchTree
    BinarySearchTree bst;

    // EXPECT_FALSE(выржение) проверяет, на то что оно ложно.
    EXPECT_FALSE(bst.search(99));   // search(99) ищет несуществующий ключ в bst.
}



//=================================================
// 2) ВСТАВКА И ПОИСК КЛЮЧЕЙ
//=================================================
TEST(TestBinarySearchTree, InsertAnsSearch) {
    BinarySearchTree bst;
    bst.push(10);
    bst.push(20);
    bst.push(80);
    bst.push(70);
    bst.push(90);
    bst.push(50);

    // EXPECT_TRUE(выржение) проверяет, на то что оно истинно.
    EXPECT_TRUE(bst.search(10));
    EXPECT_TRUE(bst.search(20));
    EXPECT_TRUE(bst.search(50));
    EXPECT_TRUE(bst.search(70));
    EXPECT_TRUE(bst.search(80));
    EXPECT_TRUE(bst.search(90));

    // Число 60 не добавляли, проверим реакцию.
    EXPECT_FALSE(bst.search(60));

    // Повторный поиск: поиск не должен удалять ключ.
    EXPECT_TRUE(bst.search(20));
}



//=================================================
// 3) УДАЛЕНИЕ КЛЮЧА И СОХРАНЕНИЕ ОСТАЛЬНЫХ
//=================================================
TEST(TestBinarySearchTree, RemoveExistingKey) {
    BinarySearchTree bst;

    // ЗАПОЛНЕНИЕ ДЕРЕВА КЛЮЧАМИ
    bst.push(10);
    bst.push(20);
    bst.push(80);
    bst.push(70);
    bst.push(90);
    bst.push(50);

    // ПРОВЕРКА НА ПРИСУТСТВИЕ КЛЮЧА
    // ASSERT_TRUE — фатальная проверка: при false выполнение текущего теста прекращается.
    // Если нет ключа ещё до удаления, то преращаем текущую проверку.
    // Иначе проверка на отсутствие после pop могла бы пройти даже при сломанном push.
    ASSERT_TRUE(bst.search(50));
    ASSERT_TRUE(bst.search(10));
    ASSERT_TRUE(bst.search(90));
    ASSERT_TRUE(bst.search(20));
    ASSERT_TRUE(bst.search(70));
    ASSERT_TRUE(bst.search(80));


    // УДАЛЕНИЕ КЛЮЧА
    bst.pop(50);
    EXPECT_FALSE(bst.search(50)); // Убеждаемся что ключ удалился

    // удаление одного ключа не должно удалятьдругие ключи.
    EXPECT_TRUE(bst.search(10));
    EXPECT_TRUE(bst.search(20));
    EXPECT_TRUE(bst.search(70));
    EXPECT_TRUE(bst.search(80));
    EXPECT_TRUE(bst.search(90));
}



//=================================================
// 4) УДАЛЕНИЕ ОТСУТСТВУЮЩЕГО КЛЮЧА
//=================================================
TEST(TestBinarySearchTree, RemoveMissingKey) {
    BinarySearchTree bst;
    bst.push(10);
    bst.push(30);

    // Контракт: если ключа нет, pop ничего не меняет и не бросает
    // исключение. Необработанное исключение GoogleTest отметит как сбой.
    bst.pop(99);
    EXPECT_FALSE(bst.search(99));
    EXPECT_TRUE(bst.search(10));
    EXPECT_TRUE(bst.search(30));
}



//=================================================
// 5) ПОВТОРНАЯ ВСТАВКА (УНИКАЛЬНЫЕ КЛЮЧИ)
//=================================================
TEST(TestBinarySearchTree, DuplicateKey) {
    BinarySearchTree bst;
    bst.push(7);
    bst.push(7);
    ASSERT_TRUE(bst.search(7));

    // По нашему контракту после двух одинаковых вставок
    // существует только один ключ.
    // Поэтому после одного удаления поиск должен вернуть false.
    bst.pop(7);
    EXPECT_FALSE(bst.search(7));
}



//=================================================
// 6) УДАЛЕНИЕ ПОСЛЕДЖНЕГО КЛЮЧА И ПОВТОРНАЯ ВСТАВКА
//=================================================
TEST(TestBinarySearchTree, RemoveLastAndInsertAgain) {
    BinarySearchTree bst;
    bst.push(5);                    // Добавили в пустое дерево 5
    ASSERT_TRUE(bst.search(5));     // Проверили что 5 приутствует
    bst.pop(5);                     // Удалили 5, теперь дерево пустое.
    EXPECT_FALSE(bst.search(5));    // как минимум 5 там не должно быть, проверяем.

    // Контракт: удаление из пустого дерева безопасно, работаспособность объекта не нарушена.
    bst.pop(5);
    bst.push(5);
    EXPECT_TRUE(bst.search(5));
}


/*
 * Примечание: эти тесты проверяют поведение методов.
 * Они не могут доказать, что внутри действительно используется дерево,
 * а также не проверяют высоту, балансировку или сложность алгоритмов.
 */
