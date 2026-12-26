#include <vector>
#include <utility>

class MyHashMap {
private:
  vector<pair<int, int>> v;

public:
  MyHashMap() {}

  void put(int key, int value) {
    if (key + 1 > v.size()) {
      v.resize(key + 1);
    }
    v[key] = {true, value};
  }

  int get(int key) {
    if (key + 1 > v.size() || v[key].first == false)
      return -1;
    return v[key].second;
  }

  void remove(int key) { v[key].first = false; }
};

/**
 * Your MyHashMap object will be instantiated and called as such:
 * MyHashMap* obj = new MyHashMap();
 * obj->put(key,value);
 * int param_2 = obj->get(key);
 * obj->remove(key);
 */

int() main {

}
