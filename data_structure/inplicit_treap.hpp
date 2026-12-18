template<class T>
struct ImplicitTreap{
    struct Node{
        Node* l = nullptr;
        Node* r = nullptr;
        T val;
        unsigned int pri;
        int sz = 1;
        Node(T x, unsigned int p) : val(x), pri(p) {}
    };

    Node* root = nullptr;
    mt19937 mt{random_device{}()};

    int node_size(Node* v) {
        if(!v) return 0;
        return v->sz;
    }

    void update(Node* v) {
        if(!v) return;
        v->sz = 1 + node_size(v->l) + node_size(v->r);
    }

    // 先頭 k 個と、それ以降に分割
    pair<Node*, Node*> split(Node* v, int k) {
        if(!v) return {nullptr, nullptr};

        if(node_size(v->l) >= k) {
            auto [l, r] = split(v->l, k);
            v->l = r;
            update(v);
            return {l, v};
        }
        else {
            auto [l, r] = split(v->r, k - node_size(v->l) - 1);
            v->r = l;
            update(v);
            return {v, r};
        }
    }

    // l の後ろに r を連結
    Node* merge(Node* l, Node* r) {
        if(!l) return r;
        if(!r) return l;

        if(l->pri > r->pri) {
            l->r = merge(l->r, r);
            update(l);
            return l;
        }
        else {
            r->l = merge(l, r->l);
            update(r);
            return r;
        }
    }

    Node* kth_element(int k) {
        Node* v = root;

        while(v) {
            int ls = node_size(v->l);

            if(k < ls) {
                v = v->l;
            }
            else if(k == ls) {
                return v;
            }
            else {
                k -= ls + 1;
                v = v->r;
            }
        }

        return nullptr;
    }

    // x を k 番目に挿入
    void insert_at(int k, T x) {
        auto [l, r] = split(root, k);
        root = merge(merge(l, new Node(x, mt())), r);
    }

    // k 番目を削除
    void erase_at(int k) {
        auto [l, mr] = split(root, k);
        auto [m, r] = split(mr, 1);

        delete m;
        root = merge(l, r);
    }

    T get(int k) {
        return kth_element(k)->val;
    }

    T& operator[](int k) {
        return kth_element(k)->val;
    }

    int size() {
        return node_size(root);
    }

    bool empty() {
        return !root;
    }

    void push_back(T x) {
        insert_at(size(), x);
    }

    void push_front(T x) {
        insert_at(0, x);
    }

    void pop_back() {
        erase_at(size() - 1);
    }

    void pop_front() {
        erase_at(0);
    }
};