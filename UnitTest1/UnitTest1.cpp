#include "pch.h"
#include "CppUnitTest.h"
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

struct Subscriber {
    string phoneNumber;
    string ownerName;
};

struct ListNode {
    Subscriber data;
    ListNode* next;
};


ListNode* createNode(const Subscriber& sub) {
    ListNode* newNode = new ListNode();
    newNode->data = sub;
    newNode->next = nullptr;
    return newNode;
}

void addSubscriber(ListNode*& head, const Subscriber& sub) {
    ListNode* newNode = createNode(sub);
    if (!head) {
        head = newNode;
    }
    else {
        ListNode* current = head;
        while (current->next) {
            current = current->next;
        }
        current->next = newNode;
    }
}

ListNode* findSubscriber(ListNode* head, const string& phone) {
    ListNode* current = head;
    while (current) {
        if (current->data.phoneNumber == phone) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

bool removeSubscriber(ListNode*& head, const string& phone) {
    if (!head) return false;

    if (head->data.phoneNumber == phone) {
        ListNode* temp = head;
        head = head->next;
        delete temp;
        return true;
    }

    ListNode* current = head;
    while (current->next && current->next->data.phoneNumber != phone) {
        current = current->next;
    }

    if (current->next) {
        ListNode* temp = current->next;
        current->next = current->next->next;
        delete temp;
        return true;
    }
    return false;
}

void sortList(ListNode* head) {
    if (!head || !head->next) return;
    bool swapped;
    ListNode* current;
    ListNode* lastSorted = nullptr;

    do {
        swapped = false;
        current = head;
        while (current->next != lastSorted) {
            if (current->data.phoneNumber > current->next->data.phoneNumber) {
                swap(current->data, current->next->data);
                swapped = true;
            }
            current = current->next;
        }
        lastSorted = current;
    } while (swapped);
}

double calculatePayment(int minutes, double ratePerMinute) {
    return minutes * ratePerMinute;
}

void freeList(ListNode*& head) {
    while (head) {
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
}

namespace UnitTestList
{
    TEST_CLASS(LinkedListVariant18Tests)
    {
    public:

        TEST_METHOD(Test_CreateNode)
        {
            Subscriber sub = { "0991234567", "Іванов Іван" };
            ListNode* node = createNode(sub);

            Assert::IsNotNull(node);
            Assert::AreEqual(string("0991234567"), node->data.phoneNumber);
            Assert::AreEqual(string("Іванов Іван"), node->data.ownerName);
            Assert::IsNull(node->next);

            delete node;
        }

        TEST_METHOD(Test_AddSubscriber)
        {
            ListNode* head = nullptr;
            Subscriber sub1 = { "111", "User1" };
            Subscriber sub2 = { "222", "User2" };

            addSubscriber(head, sub1);
            Assert::IsNotNull(head);
            Assert::AreEqual(string("111"), head->data.phoneNumber);

            addSubscriber(head, sub2);
            Assert::IsNotNull(head->next);
            Assert::AreEqual(string("222"), head->next->data.phoneNumber);

            freeList(head);
        }

        TEST_METHOD(Test_FindSubscriber)
        {
            ListNode* head = nullptr;
            addSubscriber(head, { "333", "TestUser3" });
            addSubscriber(head, { "444", "TestUser4" });

            ListNode* found = findSubscriber(head, "444");
            Assert::IsNotNull(found);
            Assert::AreEqual(string("TestUser4"), found->data.ownerName);

            ListNode* notFound = findSubscriber(head, "999");
            Assert::IsNull(notFound);

            freeList(head);
        }

        TEST_METHOD(Test_RemoveSubscriber)
        {
            ListNode* head = nullptr;
            addSubscriber(head, { "111", "A" });
            addSubscriber(head, { "222", "B" });
            addSubscriber(head, { "333", "C" });

            bool isRemoved = removeSubscriber(head, "222");
            Assert::IsTrue(isRemoved);
            Assert::IsNull(findSubscriber(head, "222"));

            Assert::AreEqual(string("333"), head->next->data.phoneNumber);

            removeSubscriber(head, "111");
            Assert::AreEqual(string("333"), head->data.phoneNumber);

            Assert::IsFalse(removeSubscriber(head, "999"));

            freeList(head);
        }

        TEST_METHOD(Test_SortList)
        {
            ListNode* head = nullptr;
           
            addSubscriber(head, { "555", "User C" });
            addSubscriber(head, { "111", "User A" });
            addSubscriber(head, { "333", "User B" });

            sortList(head);

            Assert::AreEqual(string("111"), head->data.phoneNumber);
            Assert::AreEqual(string("333"), head->next->data.phoneNumber);
            Assert::AreEqual(string("555"), head->next->next->data.phoneNumber);

            freeList(head);
        }

        TEST_METHOD(Test_CalculatePayment)
        {
            int minutes = 15;
            double rate = 2.50;
            double expected = 37.50;

            double actual = calculatePayment(minutes, rate);

            Assert::AreEqual(expected, actual, 0.001, L"Розрахунок вартості дзвінка невірний");
        }
    };
}