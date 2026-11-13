#include<set>  // set 與 multiset 皆定義在 <set> 標頭檔中

#include<iostream>
#include<string>
#include<vector>
#include<algorithm>  // set_intersection、set_union、set_difference、set_symmetric_difference、includes
#include<iterator>   // inserter
using namespace std;

// 輔助函式: 印出任意容器(set/multiset/自訂排序的set...)的內容
// 格式為 "tag 元素 元素 ... "，最後換行
template<typename C>
void printAll(const string& tag, const C& c){
    cout<< tag <<' ';
    for (const auto& x : c) cout<< x <<' ';
    cout<<endl;
}

int main(){
    // ---------- Step1: insert 與其回傳值 ----------
    set<int> concert;
    cout<<"[Step1] insert: ";
    for (int id : {40, 10, 30, 10, 20}){
        // insert 回傳 pair<iterator, bool>，.second 表示是否新增成功
        cout<< concert.insert(id).second <<' ';
    }
    cout<<endl;
    printAll("[Step1]", concert);  // 自動排序、去重


    // ---------- Step2: emplace 與其回傳值 ----------
    cout<<"[Step2] emplace: ";
    cout<< concert.emplace(50).second <<' ';  // 50不存在，成功
    cout<< concert.emplace(30).second <<' ';  // 30已存在，失敗
    cout<<endl;
    printAll("[Step2]", concert);


    // ---------- Step3: 範圍insert ----------
    vector<int> late = {60, 15, 20, 70, 15, 80, 5};
    size_t sizeBefore = concert.size();
    concert.insert(late.begin(), late.end());  // 重複的15與20會被自動忽略
    cout<<"[Step3] size: "<< sizeBefore <<" -> "<< concert.size() <<endl;
    printAll("[Step3]", concert);


    // ---------- Step4: find 與 count ----------
    auto it30 = concert.find(30);
    cout<<"[Step4] find(30)=";
    if (it30 != concert.end()) cout<< *it30;  // 先確認不是end()才能解參考
    else cout<<"none";
    cout<<", count(35)="<< concert.count(35) <<endl;


    // ---------- Step5: erase(元素值) ----------
    int erased1 = concert.erase(20);  // 回傳實際刪除的個數
    int erased2 = concert.erase(99);  // 99不存在，回傳0
    cout<<"[Step5] erase(20)="<< erased1 <<", erase(99)="<< erased2 <<endl;
    printAll("[Step5]", concert);


    // ---------- Step6: erase(iterator) ----------
    auto it40 = concert.find(40);
    auto nextIt = concert.erase(it40);  // 回傳被刪除元素「後一個」元素的iterator
    cout<<"[Step6] next="<< *nextIt <<endl;  // 此處確定40不是最後一個元素，所以nextIt不是end()
    printAll("[Step6]", concert);


    // ---------- Step7: 範圍刪除 ----------
    // 刪除區間 [begin, lower_bound(15))，即所有「小於15」的元素
    concert.erase(concert.begin(), concert.lower_bound(15));
    printAll("[Step7]", concert);


    // ---------- Step8: 邊界查詢 ----------
    // 此時 concert = {15, 30, 50, 60, 70, 80}
    auto lb = concert.lower_bound(50);  // 第一個 >= 50
    cout<<"[Step8] lower_bound(50)="<< *lb <<endl;

    auto ub = concert.upper_bound(50);  // 第一個 > 50
    cout<<"[Step8] upper_bound(50)="<< *ub <<endl;

    auto eq = concert.equal_range(50);  // {lower_bound(50), upper_bound(50)}
    cout<<"[Step8] equal_range(50)="<< *eq.first <<' '<< *eq.second <<endl;

    auto lb90 = concert.lower_bound(90);  // 沒有任何元素 >= 90，回傳end()
    cout<<"[Step8] lower_bound(90)=";
    if (lb90 == concert.end()) cout<<"end";  // 不可對end()解參考
    else cout<< *lb90;
    cout<<endl;


    // ---------- Step9: 三種遍歷方式 ----------
    cout<<"[Step9][iterator] ";
    for (set<int>::iterator it = concert.begin(); it != concert.end(); ++it){
        cout<< *it <<' ';
    }
    cout<<endl;

    cout<<"[Step9][reverse] ";
    for (auto rit = concert.rbegin(); rit != concert.rend(); ++rit){
        cout<< *rit <<' ';
    }
    cout<<endl;

    cout<<"[Step9][range-for] ";
    for (const int& x : concert){
        cout<< x <<' ';
    }
    cout<<endl;


    // ---------- Step10: size 與 empty ----------
    cout<<"[Step10] size="<< concert.size() <<", empty="<< concert.empty() <<endl;


    // ---------- Step11 ~ Step14: 集合運算 ----------
    set<int> workshop = {30, 40, 50, 90, 100};

    set<int> inter;  // Step11: 交集
    set_intersection(concert.begin(), concert.end(), workshop.begin(), workshop.end(),
                     inserter(inter, inter.begin()));
    printAll("[Step11] 交集:", inter);

    set<int> uni;  // Step12: 聯集
    set_union(concert.begin(), concert.end(), workshop.begin(), workshop.end(),
              inserter(uni, uni.begin()));
    printAll("[Step12] 聯集:", uni);

    set<int> diff;  // Step13: 差集 (concert - workshop)
    set_difference(concert.begin(), concert.end(), workshop.begin(), workshop.end(),
                   inserter(diff, diff.begin()));
    printAll("[Step13] 差集:", diff);

    set<int> symDiff;  // Step14: 對稱差集
    set_symmetric_difference(concert.begin(), concert.end(), workshop.begin(), workshop.end(),
                             inserter(symDiff, symDiff.begin()));
    printAll("[Step14] 對稱差集:", symDiff);


    // ---------- Step15: includes ----------
    set<int> vip = {30, 50}, vip2 = {30, 55};
    // includes(大集合的範圍, 小集合的範圍): 判斷大集合是否包含小集合的所有元素
    bool inc1 = includes(concert.begin(), concert.end(), vip.begin(), vip.end());
    bool inc2 = includes(concert.begin(), concert.end(), vip2.begin(), vip2.end());
    cout<<"[Step15] includes(vip)="<< inc1 <<", includes(vip2)="<< inc2 <<endl;


    // ---------- Step16: 複製建構、clear、swap ----------
    set<int> backup(concert);  // 複製建構，backup與concert互相獨立
    concert.clear();
    cout<<"[Step16] concert size="<< concert.size() <<", backup size="<< backup.size() <<endl;

    concert.swap(backup);  // 交換後 concert 取回原本的內容，backup變成空的
    cout<<"[Step16] after swap: concert size="<< concert.size() <<", backup size="<< backup.size() <<endl;
    printAll("[Step16]", concert);


    // ---------- Step17: 範圍建構 + 自訂排序 ----------
    set<int, greater<int>> ranked(concert.begin(), concert.end());
    printAll("[Step17]", ranked);
    cout<<"[Step17] first="<< *ranked.begin() <<endl;  // 由大到小排序，第一個元素即為最大值


    // ---------- Step18: set<string> 與 set<pair<int,int>> ----------
    set<string> bands = {"rock", "jazz", "folk", "rock", "blues"};
    printAll("[Step18] bands:", bands);  // 字串依字典順序排序，重複的"rock"只保留一個

    set<pair<int,int>> slots = {{14,30}, {9,0}, {14,0}, {9,0}};
    cout<<"[Step18] slots: ";
    for (const auto& p : slots){
        cout<<'{'<< p.first <<','<< p.second <<"} ";
    }
    cout<<endl;  // 先比first，first相同再比second


    // ---------- Step19: multiset ----------
    multiset<int> scores = {5, 4, 5, 3, 5, 4};
    cout<<"[Step19] count(5)="<< scores.count(5) <<endl;

    // 只刪除一筆: 必須用find()找到其中一個，再用erase(iterator)刪除
    scores.erase(scores.find(5));
    cout<<"[Step19] after erasing one 5: count(5)="<< scores.count(5) <<", size="<< scores.size() <<endl;

    // erase(值) 會把所有相同值都刪除，回傳實際刪除的筆數
    size_t removed = scores.erase(4);
    cout<<"[Step19] erase(4) removed "<< removed <<endl;
    printAll("[Step19]", scores);
}


// Generated by Claude 20260817
