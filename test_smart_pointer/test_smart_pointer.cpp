// test_smart_pointer.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include <memory>    // std::unique_ptr, std::shared_ptr
#include <utility>   // std::move

struct Node
{
	int data;
    Node* next;
//	std::shared_ptr<Node> next;
	Node(int val) : data(val), next(nullptr) {}
};
void deleteP(Node* p)
{
    if (p != nullptr)
    {
        delete[] p;
        p = nullptr;  // useless
        printf("unique pointer is deleted.\n");
    }
}
// Three ways to define a deleter for unique_ptr.
typedef void(*del) (Node*);
typedef decltype (deleteP)* dp;   // decltype - get the type of deleteP
using delp = void(*) (Node*);

int main()
{
	// unique_ptr example
	// initialize a unique_ptr with an allocated ptr
    Node* rawPtr1 = new Node(1);
    Node* rawPtr2 = new Node(2);
    Node* rawPtr3 = new Node(3);
    std::unique_ptr<Node> uptr1(rawPtr1);
    std::unique_ptr<Node, del> uptr2(rawPtr2, deleteP);

    auto deleter = [&rawPtr3](Node* p) {
        if (p != nullptr) {
            delete[] p;
         //   rawPtr3 = nullptr;   useless, it already passed to uptr2
            printf("unique_ptr deleted\n");
        }
        };
    std::unique_ptr<Node, decltype(deleter)> uptr3(rawPtr3, deleter);
	// initialize a unique_ptr with make_unique, inported in C++14
    std::unique_ptr<Node> uptr4 = std::make_unique<Node>(4);
    
	// use uptr1, uptr2, uptr3 as needed
	uptr1->data = 100; 
	uptr2->data = 200;
	uptr3->data = 300;
	uptr4->data = 400;
	if (uptr1.get() != rawPtr1)
		std::cout << "uptr1 does not own rawPtr1" << std::endl;
	else
		std::cout << "uptr1 owns rawPtr1" << std::endl;     
    std::unique_ptr<Node> uptr5 = std::move(uptr4);

	// shared_ptr example
    Node* n1 = new Node(1);
    std::shared_ptr<Node> sptr1(n1);
    std::shared_ptr<Node> sptr2 = sptr1;
    // init with deleter
	std::shared_ptr<Node> sptr3(new Node(11), [](Node* p) {
		if (p != nullptr) {
			delete[] p;
			printf("shared_ptr deleted\n");
		}
		});

    std::shared_ptr<Node> sptr4 = std::make_shared<Node>(22);

    std::cout << "value: " << sptr1->data << '\n';
    std::cout << "use_count: " << sptr1.use_count() << '\n';
    std::cout << "use_count: " << sptr2.use_count() << '\n';
    sptr2.reset();
    std::cout << "use_count after reset: " << sptr1.use_count() << '\n';
}
