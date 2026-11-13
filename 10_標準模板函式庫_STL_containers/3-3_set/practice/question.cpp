/*
======================================================================
《set綜合練習題》—— 校慶演唱會報名管理系統
======================================================================

情境:
某校慶活動使用 std::set<int> 來管理「演唱會報名名單」(元素為學號)
之所以選用set而非vector，是因為這個系統有以下需求：
  - 同一位學生不可重複報名(set的元素不可重複)
  - 名單需要自動依學號由小到大排列(set會自動排序)
  - 需要快速查詢某位學生是否已報名(O(log n))
  - 需要將「演唱會」與「工作坊」兩份名單做交集、聯集、差集等集合運算

------------------------------------------------------------
請依序完成以下 Step1 ~ Step19 的操作(請完全依照步驟順序執行，
因為每一步都是基於「前一步執行完的結果」繼續操作，順序錯誤會導致
後面的答案跟著錯誤)。每完成一步，請依照題目要求印出結果(不要求輸出
格式須與範例解答一模一樣，但「元素順序與數值」必須正確)：

【Step1】建立一個空的 set<int> concert(演唱會報名名單)。
         請依序用 insert() 嘗試報名學號: 40, 10, 30, 10, 20
         (其中10重複報名了兩次)。
         請利用 insert() 的「回傳值」，印出每一次是否報名成功
         (成功印1，失敗印0，以空白分隔)，最後再印出 concert 的內容

【Step2】請依序用 emplace() 報名學號 50 與 30。
         同樣利用回傳值，印出這兩次是否報名成功，再印出 concert
         (此步驟是為了練習emplace()，不可使用insert())

【Step3】遲到報名的名單為 vector<int> late = {60, 15, 20, 70, 15, 80, 5}。
         請使用 insert(first, last) 一次把整個 late 加入 concert
         (不可使用迴圈搭配單個insert)。
         請印出「加入前」與「加入後」的人數(size)，再印出 concert
         (提示: late中重複的學號，set會自動忽略)

【Step4】請用 find() 查詢學號30是否已報名：
         若有找到，印出該學號；找不到則印出 none。
         再用 count() 查詢學號35，印出 count() 的回傳值
         (提示: 使用find()的結果前，必須先確認它不等於 end())

【Step5】學號20的學生取消報名，請用「依元素值刪除」的 erase(值) 刪除，
         並印出它的回傳值；
         接著再嘗試用 erase(值) 刪除學號99(此人根本沒報名)，印出它的回傳值；
         最後印出 concert
         (提示: erase(值)的回傳值代表「實際刪除了幾個元素」)

【Step6】學號40的學生取消報名。
         此步驟請先用 find() 找到該元素的位置，再用「依迭代器刪除」的
         erase(iterator) 刪除，並利用 erase() 的回傳值
         (指向被刪除元素「後一個」元素的iterator)，
         印出「被刪除學號的下一個學號」。最後印出 concert

【Step7】學號「小於15」的學生因違規被停權，請一次將他們全部移出名單。
         請使用「範圍刪除」erase(first, last) 搭配 lower_bound() 完成，
         不可使用迴圈逐一刪除。最後印出 concert
         (提示: erase(first, last) 刪除的區間為 [first, last)，不含last)

【Step8】邊界查詢。請依序印出以下四個結果：
         (a) lower_bound(50) 所指向的學號
         (b) upper_bound(50) 所指向的學號
         (c) equal_range(50) 回傳的pair中，first與second所指向的學號
         (d) lower_bound(90) 所指向的學號；若它等於end()，請印出 end
         (提示: 絕對不可以對 end() 做解參考 *，會造成未定義行為)

【Step9】請分別用以下三種方式遍歷 concert 並印出：
         (a) 使用「正向迭代器(iterator)」
         (b) 使用「反向迭代器(reverse_iterator)」
         (c) 使用 range-based for 搭配 const int&
         驗證 (a)(c) 輸出相同，(b) 恰好與它們互為顛倒

【Step10】請印出 concert 目前的人數(size)，以及它是否為空(empty)

【Step11】工作坊的報名名單為 set<int> workshop = {30, 40, 50, 90, 100}
          (Step11 ~ Step15 都會使用到它)。
          請用 <algorithm> 的 set_intersection() 搭配 inserter()，
          求出「兩個活動都有報名」的學號(交集)，存入一個新的set並印出

【Step12】請用 set_union() 求出「至少報名其中一個活動」的學號(聯集)，
          存入一個新的set並印出

【Step13】請用 set_difference() 求出「只報名演唱會，沒有報名工作坊」
          的學號(差集: concert - workshop)，存入一個新的set並印出
          (提示: 差集有順序性，concert與workshop的位置不可以放反)

【Step14】請用 set_symmetric_difference() 求出「只報名其中一個活動」
          的學號(對稱差集)，存入一個新的set並印出

【Step15】VIP名單 vip = {30, 50}，另一份名單 vip2 = {30, 55}。
          請用 includes() 分別判斷 concert 是否「包含」vip 與 vip2 的
          全部學號，印出兩個判斷結果
          (提示: includes() 的參數順序是「先放大集合的範圍，
           再放小集合的範圍」)

【Step16】為了避免誤操作，請先用「複製建構」建立 backup，內容為 concert 的複本。
          接著用 clear() 清空 concert，印出此時 concert 與 backup 的人數；
          再用 swap() 成員函式，把 backup 的內容換回 concert，
          再次印出 concert 與 backup 的人數，並印出 concert 的內容
          (提示: 使用swap之後，backup應為空)

【Step17】請用「兩個iterator範圍的建構方式」搭配自訂排序 greater<int>，
          以 concert 的內容建立一個「由大到小」排序的 set，命名為 ranked，
          印出 ranked 的內容，並另外印出 ranked 的第一個元素
          (即最大的學號)

【Step18】(a) 宣告 set<string> bands，初始內容為
              {"rock", "jazz", "folk", "rock", "blues"}，印出 bands
              (觀察字串的排序方式與重複元素的處理)
          (b) 宣告 set<pair<int,int>> slots，pair的內容為 {時, 分}，
              初始內容為 {{14,30}, {9,0}, {14,0}, {9,0}}，
              請依序印出每個pair，格式為 {時,分}
              (觀察pair的排序規則: 先比first，first相同再比second)

【Step19】活動結束後有一份回饋評分，使用 multiset<int> scores = {5, 4, 5, 3, 5, 4}。
          請依序完成並印出：
          (a) 評分5出現的次數(count)
          (b) 只刪除「一筆」評分5(其餘的5必須保留)，
              再印出評分5剩下的次數與目前的總筆數(size)
              (提示: erase(值) 會把所有相同值都刪除，這裡不能直接使用)
          (c) 用 erase(值) 刪除評分4，印出實際刪除的筆數
          (d) 印出 scores 最後的內容
======================================================================
*/

/*
範例輸出:
[Step1] insert: 1 1 1 0 1 
[Step1] 10 20 30 40 
[Step2] emplace: 1 0 
[Step2] 10 20 30 40 50 
[Step3] size: 5 -> 10
[Step3] 5 10 15 20 30 40 50 60 70 80 
[Step4] find(30)=30, count(35)=0
[Step5] erase(20)=1, erase(99)=0
[Step5] 5 10 15 30 40 50 60 70 80 
[Step6] next=50
[Step6] 5 10 15 30 50 60 70 80 
[Step7] 15 30 50 60 70 80 
[Step8] lower_bound(50)=50
[Step8] upper_bound(50)=60
[Step8] equal_range(50)=50 60
[Step8] lower_bound(90)=end
[Step9][iterator] 15 30 50 60 70 80 
[Step9][reverse] 80 70 60 50 30 15 
[Step9][range-for] 15 30 50 60 70 80 
[Step10] size=6, empty=0
[Step11] 交集: 30 50 
[Step12] 聯集: 15 30 40 50 60 70 80 90 100 
[Step13] 差集: 15 60 70 80 
[Step14] 對稱差集: 15 40 60 70 80 90 100 
[Step15] includes(vip)=1, includes(vip2)=0
[Step16] concert size=0, backup size=6
[Step16] after swap: concert size=6, backup size=0
[Step16] 15 30 50 60 70 80 
[Step17] 80 70 60 50 30 15 
[Step17] first=80
[Step18] bands: blues folk jazz rock 
[Step18] slots: {9,0} {14,0} {14,30} 
[Step19] count(5)=3
[Step19] after erasing one 5: count(5)=2, size=5
[Step19] erase(4) removed 2
[Step19] 3 5 5 
*/
