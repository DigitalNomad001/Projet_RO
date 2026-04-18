#include <iostream>//引入标准输入输出库。它让你可以使用：cout,cin,endl
#include <fstream>//引入文件输入输出库。它让你可以使用：ifstream,ofstream
#include <vector>
#include <string>

using namespace std;
/*using namespace std;

这一行的作用是：

告诉编译器，后面标准库里的名字可以直接写，不用每次都加 std::*/

struct Item {
    long long id;
    long long profit;
    long long weight;
};

int main() {
    string filename = "../data/problemInstances/n_400_c_1000000_g_2_f_0.1_eps_0_s_100/test.in";

    ifstream fin(filename);//打开一个文件来读. 创建一个文件输入流对象 fin，并尝试打开 filename 对应的文件。

    if (!fin) {
        cout << "无法打开文件: " << filename << endl;
        return 1;
    }

    long long n;//定义变量 n，用来保存物品数量。
    fin >> n;/*从文件里读入第一个数字，存到 n 里。

根据 test.in 格式，第一行就是物品总数。

例如文件第一行是：

400*/

    vector<Item> items;//创建一个动态数组 items，专门用来保存所有物品
    items.reserve(n);//提前给 items 预留 n 个位置。
    /*提前给 items 预留 n 个位置。

它的好处是：
提高效率，减少后面反复扩容的次数，这不是必须写，但写了更好。
注意：reserve(n) 只是预留空间，不是说已经有 n 个元素了。，现在 items 还是空的，只是容量准备好了*/



    for (long long i = 0; i < n; i++) {
        Item item;
        fin >> item.id >> item.profit >> item.weight;/*这一行表示：从文件当前这一行读 3 个数，分别存到这个物品的 id、profit、weight 中。
   例如如果文件里当前这一行是：0 5001000076 5001000065
   那执行后：
    item.id = 0
    item.profit = 5001000076
    item.weight = 5001000065*/
        items.push_back(item);//把刚刚读好的这个物品，加入到 items 数组的末尾。
    }

    long long capacity;
    fin >> capacity;//读取capacity

    cout << "Reussi à lire les données" << endl;
    cout << "nombre de Objet n = " << n << endl;
    cout << "la capacité de sac: capacity = " << capacity << endl;

    cout << "les informations des 5 premiers données:" << endl;
    for (long long i = 0; i < 5 && i < n; i++) {
        cout << "id = " << items[i].id
             << ", profit = " << items[i].profit
             << ", weight = " << items[i].weight << endl;
    }

    return 0;
}