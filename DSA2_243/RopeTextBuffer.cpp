#include "RopeTextBuffer.h"

template <typename T>
DoublyLinkedList<T>::DoublyLinkedList() 
{
    this->length=0;
    head = new Node();
    tail = new Node(); 
    head->next = tail;
    tail->prev = head;
}

template <typename T>
DoublyLinkedList<T>::~DoublyLinkedList()
{
    while (head != nullptr)
    {
        Node *temp = head;
        head = head->next;
        delete temp;
    }
}

template <typename T>
void DoublyLinkedList<T>::insertAtHead(T data)
{
    Node *newNode = new Node(data, head, head->next);
    head->next->prev = newNode;
    head->next = newNode;
    length++;
}

template <typename T>
void DoublyLinkedList<T>::insertAtTail(T data)
{
    Node *newNode = new Node(data, tail->prev, tail);
    tail->prev->next = newNode;
    tail->prev = newNode;
    length++;
}

template <typename T>
void DoublyLinkedList<T>::insertAt(int index, T data)
{
    if (index < 0 || index > length)
        throw out_of_range("Index is invalid!");
    if (index == 0)
        return insertAtHead(data);
    if (index == length)
        return insertAtTail(data);

    Node *curr = head->next;
    for (int i = 0; i < index; i++)
        curr = curr->next;
    Node *newNode = new Node(data, curr->prev, curr);
    curr->prev->next = newNode;
    curr->prev = newNode;
    length++;
}

template <typename T>
void DoublyLinkedList<T>::deleteAt(int index)
{
    if (index < 0 || index >= length)
        throw out_of_range("Index is invalid!");
    Node *curr = head->next;
    for (int i = 0; i < index; i++)
        curr = curr->next;
    curr->prev->next = curr->next;
    curr->next->prev = curr->prev;
    delete curr;
    length--;
}

template <typename T>
T &DoublyLinkedList<T>::get(int index) const
{
    if (index < 0 || index >= length)
        throw out_of_range("Index is invalid!");
    Node *curr = head->next;
    for (int i = 0; i < index; i++)
        curr = curr->next;
    return curr->data;
}

template <typename T>
int DoublyLinkedList<T>::indexOf(T item) const
{
    Node *curr = head->next;
    for (int i = 0; i < length; i++)
    {
        if (curr->data == item)
            return i;
        curr = curr->next;
    }
    return -1;
}

template <typename T>
bool DoublyLinkedList<T>::contains(T item) const
{
    return indexOf(item) != -1;
}

template <typename T>
int DoublyLinkedList<T>::size() const
{
    return length;
}

template <typename T>
void DoublyLinkedList<T>::reverse()
{
    if (length <= 1)
        return;
    Node *curr = head;
    while (curr != nullptr)
    {
        Node *temp = curr->next;
        curr->next = curr->prev;
        curr->prev = temp;
        curr = temp;
    }
    Node *temp = head;
    head = tail;
    tail = temp;
}

template <typename T>
string DoublyLinkedList<T>::toString(string (*convert2str)(T &)) const
{
    string result = "[";
    Node *curr = head->next;
    ostringstream s;
    for (int i = 0; i < length; i++)
    {
        if (convert2str) result += convert2str(curr->data);
        else {
            s.str("");
            s << curr->data; 
            result += s.str();
        }
        if (i < length - 1) result += ", ";
        curr = curr->next;
    }
    result += "]";
    return result;
}

// ==================== NODE IMPLEMENTATION ====================

Rope::Node::Node() {
    this->left=nullptr;
    this->right=nullptr;
    this->data="";
    this->weight=0;
    this->height=1;
    this->balance=EH;
}
Rope::Node::Node(const string &s)
{
    left = nullptr;
    right = nullptr;
    data = s;
    weight = s.length();
    height = 1;
    balance = EH;
}

bool Rope::Node::isLeaf() const
{
    return !left && !right;
}

int Rope::height(Node* node) const {
    if (!node) return 0;
    return node->height;
}
int Rope::getTotalLength(Node* node) const {
    if (!node) return 0;
    if (node->isLeaf()) return node->data.length();
    return node->weight + getTotalLength(node->right);
}
void Rope::update(Node* node) {
    if (!node) return;
    
    if (node->isLeaf()) {
        node->weight = node->data.length();
    } else {
        node->weight = getTotalLength(node->left);
    }

    int hl = height(node->left);
    int hr = height(node->right);
    node->height = max(hl, hr) + 1;

    if (hl > hr) node->balance = Node::LH;
    else if (hl < hr) node->balance = Node::RH;
    else node->balance = Node::EH;
}
Rope::Node* Rope::rotateLeft(Node* x) {
    if (x == nullptr || x->right == nullptr) {
        return x;
    }
    Node* y = x->right;
    x->right = y->left;
    y->left = x;
    update(x);
    update(y);
    return y;
}
Rope::Node* Rope::rotateRight(Node* y) {
    if (y == nullptr || y->left == nullptr) {
        return y;
    }
    Node* x = y->left;
    y->left = x->right;
    x->right = y;
    update(y);
    update(x);
    return x;
}
Rope::Node* Rope::rebalance(Node* node) {
    if (!node) return nullptr;
    update(node);
    if (node->balance == Node::LH) {
        if (node->left->balance == Node::LH) {
            node = rotateRight(node);
        } else {
            node->left = rotateLeft(node->left);
            node = rotateRight(node);
        }
    } else if (node->balance == Node::RH) {
        if (node->right->balance == Node::RH) {
            node = rotateLeft(node);
        } else {
            node->right = rotateRight(node->right);
            node = rotateLeft(node);
        }
    }
    return node;
}
void Rope::split(Node* node, int index, Node*& outLeft, Node*& outRight) {
    if (!node) {
        outLeft = outRight = nullptr;
        return;
    }

    if (node->isLeaf()) {
        int len = (int)node->data.length();
        if (index <= 0) {
            outLeft = nullptr;
            outRight = new Node(node->data);
        } else if (index >= len) {
            outLeft = new Node(node->data);
            outRight = nullptr;
        } else {
            outLeft = new Node(node->data.substr(0, index));
            outRight = new Node(node->data.substr(index));
        }
        delete node;
        return;
    }

    if (index == node->weight) {
        outLeft = node->left;
        outRight = node->right;
        delete node;
        return;
    } else if (index < node->weight) {
        Node *LL=nullptr, *LR=nullptr;
        split(node->left, index, LL, LR);
        outRight = concatNodes(LR, node->right); 
        outLeft = LL;
        delete node;
        return;
    } else { 
        Node *RL=nullptr, *RR=nullptr;
        split(node->right, index - node->weight, RL, RR);
        outLeft = concatNodes(node->left, RL);
        outRight = RR;
        delete node;
        return;
    }

}

Rope::Node* Rope::concatNodes(Node* left, Node* right) {
    if (!left) return right;
    if (!right) return left;

    Node* newNode = new Node();
    newNode->data = "";
    newNode->left = left;
    newNode->right = right;
    newNode->weight = getTotalLength(left);
    update(newNode);

    if (abs(height(newNode->left) - height(newNode->right)) > 1) {
        return rebalance(newNode);
    }

    return newNode;

    
}

char Rope::charAt(Node* node, int index) const {
    if (!node) return '\0';
    if (node->isLeaf()) { 
        if (index >= 0 && index < node->data.length()) {
            return node->data[index];
        }
        return '\0';
    }
    if (index < node->weight) {
        return charAt(node->left, index);
    } else {
        return charAt(node->right, index - node->weight);
    }
}

string Rope::toString(Node* node) const {
    if (!node) return "";
    return toString(node->left) + node->data + toString(node->right);
}

void Rope::destroy(Node*& node) {
    if (!node) return;
    destroy(node->left);
    destroy(node->right);
    delete node;
    node = nullptr;
}

// ==================== ROPE IMPLEMENTATION ====================

Rope::Rope() : root(nullptr) {}

Rope::~Rope()
{
    destroy(root);
}

bool Rope::empty() const {
    return root == nullptr;
}

char Rope::charAt(int index) const {
    if (index < 0 || index >= length()) {
        throw out_of_range("Index is invalid!");
    }
    return charAt(root, index);
}


string Rope::substring(int start, int length) const {
    if (start < 0 || start > this->length()) {
        throw out_of_range("Index is invalid!");
    }
    if (length < 0 || length > this->length() - start) {
        throw out_of_range("Length is invalid!");
    }
    return substringHelper(root, start, start+length);
}

string Rope::substringHelper(Node* node, int start, int end) const {
    if (!node) return "";
    if (node->isLeaf()) {
        int len = node->data.length();
        int s = max(0, start);
        int e = min(len, end);
        if (s >= e) return "";
        return node->data.substr(s, e - s);
    }
    
    string result;
    
    if (start < node->weight) {
        result += substringHelper(node->left, start, min(node->weight, end));
    }
    if (end > node->weight) {
        int s = max(0, start - node->weight);
        int e = end - node->weight;
        if (e > s) {
            result += substringHelper(node->right, s, e);
        }
    }
    return result;
}

void Rope::insert(int index, const string& s) {
    if (s.empty()) return;
    if (index < 0 || index > length()) throw out_of_range("Index is invalid!");
    Node* left = nullptr;
    Node* right = nullptr;
    split(root, index, left, right);

    Node* newRope = nullptr;
    int start = 0;
    int n = s.length();
    
    while (start < n) {
        int chunkSize = min(CHUNK_SIZE, n - start);
        string chunk = s.substr(start, chunkSize);
        Node* leaf = new Node(chunk);
        
        if (!newRope) {
            newRope = leaf;
        } else {
            newRope = concatNodes(newRope, leaf);
        }
        start += chunkSize;
    }

    if (left) {
        root = concatNodes(left, newRope);
    } else {
        root = newRope;
    }
    
    if (right) {
        root = concatNodes(root, right);
    }
}

void Rope::deleteRange(int start, int length) {
    if (start < 0 || start > this->length()) {
        throw out_of_range("Index is invalid!");
    }
    if (length < 0 || length > this->length() - start) {
        throw out_of_range("Length is invalid!");
    }
    Node* L1, *R1;
    split(root, start, L1, R1);
    Node* L2, *R2;
    split(R1, length, L2, R2);
    root = concatNodes(L1, R2);
}

string Rope::toString() const {
    return toString(root);
}
// ==================== PUBLIC INTERFACE ====================

int Rope::length() const
{
    return getTotalLength(root);
}


// ==================== ROPETEXTBUFFER IMPLEMENTATION ====================
RopeTextBuffer::RopeTextBuffer()
{
    this->cursorPos=0;
    this->history=new HistoryManager();
    this->rope=Rope();
}

RopeTextBuffer::~RopeTextBuffer()
{
    delete history;
}

void RopeTextBuffer::insert(const string &s)
{
    if (s.empty()) return;
    
    HistoryManager::Action action;
    action.actionName = "insert";
    action.cursorBefore = cursorPos;
    action.cursorAfter = cursorPos + s.length();
    action.data = s;
    history->addAction(action);
    
    rope.insert(cursorPos, s);
    cursorPos = action.cursorAfter;
}

void RopeTextBuffer::deleteRange(int length)
{
    if (length <=0 || length > rope.length() - cursorPos) {
        throw out_of_range("Length is invalid!");
    }
    
    string deleted = rope.substring(cursorPos, length);
    
    HistoryManager::Action action;
    action.actionName = "delete";
    action.cursorBefore = cursorPos;
    action.cursorAfter = cursorPos;
    action.data = deleted;
    history->addAction(action);
    
    rope.deleteRange(cursorPos, length);
}

void RopeTextBuffer::replace(int length, const string &s)
{
    int total = rope.length();
    int len = min(length, total - cursorPos);
    string deleted = rope.substring(cursorPos, len);
    
    HistoryManager::Action action;
    action.actionName = "replace";
    action.cursorBefore = cursorPos;
    action.cursorAfter = cursorPos + s.length();
    action.data = deleted;
    action.data_replace = s;
    history->addAction(action);
    
    rope.deleteRange(cursorPos, len);
    rope.insert(cursorPos, s);
    cursorPos = action.cursorAfter;
}

void RopeTextBuffer::moveCursorTo(int index)
{
    if (index < 0 || index > rope.length())
        throw out_of_range("Index is invalid!");
    HistoryManager::Action action;
    action.actionName = "move";
    action.cursorBefore = cursorPos;
    action.cursorAfter = index;
    action.data = "J";
    history->addAction(action);
    cursorPos = index;
}

void RopeTextBuffer::moveCursorLeft()
{
    if (cursorPos <= 0)
        throw cursor_error();
    HistoryManager::Action action;
    action.actionName = "move";
    action.cursorBefore = cursorPos;
    action.cursorAfter = cursorPos - 1;
    action.data = "L";
    history->addAction(action);
    cursorPos--;
}

void RopeTextBuffer::moveCursorRight()
{
    if (cursorPos >= rope.length())
        throw cursor_error();
    HistoryManager::Action action;
    action.actionName = "move";
    action.cursorBefore = cursorPos;
    action.cursorAfter = cursorPos + 1;
    action.data = "R";
    history->addAction(action);
    cursorPos++;
}

int RopeTextBuffer::getCursorPos() const
{
    return cursorPos;
}

string RopeTextBuffer::getContent() const
{
    return rope.toString();
}

int RopeTextBuffer::findFirst(char c) const
{
    int index=0;
    while (index < rope.length()) {
        if (rope.charAt(index) == c) {
            return index;
        }
        index++;
    }
    return -1;
}

int *RopeTextBuffer::findAll(char c) const
{
    if (rope.length() == 0) return nullptr;

    int count = 0;
    for (int i = 0; i < rope.length(); i++) {
        if (rope.charAt(i) == c) {
            count++;
        }
    }
    if (count == 0) return nullptr;

    int *result = new int[count + 1];
    int index = 0;
    for (int i = 0; i < rope.length(); i++) {
        if (rope.charAt(i) == c) {
            result[index++] = i;
        }
    }
    result[count] = -1;  
    return result;
}

void RopeTextBuffer::printHistory() const
{
    history->printHistory();
}

void RopeTextBuffer::clear()
{
    rope = Rope();
    cursorPos = 0;
    delete history;
    history = new HistoryManager();
}

void RopeTextBuffer::undo()
{
    if (!history->canUndo())
        return;
    HistoryManager::Action action = history->getUndo();
    cursorPos = action.cursorBefore;
    if (action.actionName == "insert") {
        rope.deleteRange(action.cursorBefore, action.data.length());
    } else if (action.actionName == "delete") {
        rope.insert(action.cursorBefore, action.data);
    } else if (action.actionName == "replace") {
        rope.deleteRange(action.cursorBefore, action.data_replace.length());
        rope.insert(action.cursorBefore, action.data);
    }
}

void RopeTextBuffer::redo()
{
    if (!history->canRedo())
        return;
    HistoryManager::Action action = history->getRedo();
    cursorPos = action.cursorAfter;
    if (action.actionName == "insert") {
        rope.insert(action.cursorBefore, action.data);
    } else if (action.actionName == "delete") {
        rope.deleteRange(action.cursorBefore, action.data.length());
    } else if (action.actionName == "replace") {
        rope.deleteRange(action.cursorBefore, action.data.length());
        rope.insert(action.cursorBefore, action.data_replace);
    }
}

// ==================== HistoryManager ====================
RopeTextBuffer::HistoryManager::HistoryManager() {
    this->currentIndex=0;
}
RopeTextBuffer::HistoryManager::HistoryManager::~HistoryManager() {}

void RopeTextBuffer::HistoryManager::addAction(const Action &a)
{

   while (actions.size() > currentIndex) {
    actions.deleteAt(actions.size() - 1);
    }
    actions.insertAtTail(a);
    currentIndex = actions.size();
}
bool RopeTextBuffer::HistoryManager::canUndo() const
{
    return currentIndex > 0;
}

bool RopeTextBuffer::HistoryManager::canRedo() const
{
    return currentIndex < actions.size();
}

void RopeTextBuffer::HistoryManager::printHistory() const
{
    cout << "[";
    for (int i = 0; i < currentIndex; i++) {
        Action a = actions.get(i);
        cout << "(" << a.actionName << ", "
             << a.cursorBefore << ", "
             << a.cursorAfter << ", "
             << a.data << ")";
        if (i < currentIndex - 1) {
            cout << ", ";
        }
    }
    cout << "]";
}

// TODO HistoryManager