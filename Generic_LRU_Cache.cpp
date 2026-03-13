#include <bits/stdc++.h>
using namespace std;

template <typename Key, typename Value>
class LRUCache {
private:
    struct Node {
        Key key;
        Value value;
        Node* prev;
        Node* next;

        Node(Key k, Value v) : key(k), value(v), prev(nullptr), next(nullptr) {}
    };

    int capacity;
    unordered_map<Key, Node*> cache;

    Node* head;
    Node* tail;

    void remove(Node* node) {
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }

    void insertFront(Node* node) {
        node->next = head->next;
        node->prev = head;

        head->next->prev = node;
        head->next = node;
    }

public:
    LRUCache(int cap) {
        capacity = cap;

        head = new Node(Key(), Value());
        tail = new Node(Key(), Value());

        head->next = tail;
        tail->prev = head;
    }

    Value get(Key key) {
        if (cache.find(key) == cache.end())
            throw out_of_range("Key not found");

        Node* node = cache[key];

        remove(node);
        insertFront(node);

        cout<< "Value of key " << key << " is " <<node->value<<endl;
        cout << "-----------------\n";

        return node->value;
    }

    void put(Key key, Value value) {

        if (cache.find(key) != cache.end()) {
            Node* node = cache[key];
            node->value = value;

            remove(node);
            insertFront(node);
            return;
        }

        if (cache.size() == capacity) {
            Node* lru = tail->prev;

            remove(lru);
            cache.erase(lru->key);
            delete lru;
        }

        Node* node = new Node(key, value);

        insertFront(node);
        cache[key] = node;
    }

    void display() {
        Node* cur = head->next;

        cout << "Cache (MRU -> LRU):\n";

        while (cur != tail) {
            cout << cur->key << " -> " << cur->value << endl;
            cur = cur->next;
        }

        cout << "-----------------\n";
    }

    ~LRUCache() {
        Node* cur = head;

        while (cur) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
    }
};

int main() {

    LRUCache<int,string> cache(2);

    cout<<"LRUCache of size two has been created with key as int and value as string"<<endl;

    cout << "-----------------\n";

    cache.put(1,"one");
    cout<<"Adding 1 -> one"<<endl;

    cout << "-----------------\n";

    cache.put(2,"two");

    cout<<"Adding 2 -> two"<<endl;

    cout << "-----------------\n";

    cache.display();

    cout<<"Getting value with key 1"<<endl;
    cache.get(1);


    cache.put(3,"three");

    cout<<"Adding 3 -> three"<<endl;

    cache.display();

}
