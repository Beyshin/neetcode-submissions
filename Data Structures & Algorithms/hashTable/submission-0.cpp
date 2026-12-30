


class HashTable {
    class Node{
        public:
        int m_key;
        int m_val;
        Node* m_next;

        Node(int key, int val) : m_key(key), m_val(val), m_next(nullptr){};
    };
    
    
    int m_capacity;
    int m_size;
    vector<Node*> m_nodes;


    int hash(int key){
        return key % m_capacity;
    }

public:
    HashTable(int capacity) : m_capacity(capacity), m_size(0) {
        m_nodes.resize(capacity, nullptr);
    }

    void insert(int key, int value) {
        int hash_value = hash(key);
        Node* node = m_nodes[hash_value];
        if(!node){
            //node doesnt exist yet
            m_nodes[hash_value] = new Node(key, value);
            m_size++;
        }else{
            //node exist so we check all 
            Node* prev = nullptr;

            //hash duplication, we traverse nodes to find the right key
            while(node){
                if(node->m_key == key){
                    //when we find the node, we overwrite the value of it
                    node->m_val = value;
                    return;
                }
                prev = node;
                node = node->m_next;
            }
            prev->m_next = new Node(key, value);
            m_size++;
        }

          if(static_cast<float>(m_size) / m_capacity >= 0.5){
                resize();
            }
    }

    int get(int key) {
        int hash_value = hash(key);
        Node* node = m_nodes[hash_value];

        while(node){
            if(node->m_key == key){
                return node->m_val;
            }

            node = node->m_next;
        }

        return -1;
    }

    bool remove(int key) {
        int hash_value = hash(key);

        Node* node = m_nodes[hash_value];
        Node* prev = nullptr;

        while(node){
            if(node->m_key == key){
                Node* next = node->m_next;
                if(prev)
                    prev->m_next = next;
                else{
                    m_nodes[hash_value] = node->m_next;
                }
                
                delete node;
                m_size--;
                return true;
            }

            prev = node;
            node = node->m_next;
        }

        return false;
    }

    int getSize() const {
        return m_size;
    }

    int getCapacity() const {
        return m_capacity;
    }

    void resize() {
        int new_capacity = m_capacity * 2;
        vector<Node*> new_nodes(new_capacity, nullptr);

        for(Node* head : m_nodes){
            Node* node = head;
            while(node){
                Node* next = node->m_next;
                int new_hash = node->m_key % new_capacity;

                node->m_next = new_nodes[new_hash];
                new_nodes[new_hash] = node;

                node = next;
            }
        }

        m_capacity = new_capacity;
        m_nodes = std::move(new_nodes);
    }
};
