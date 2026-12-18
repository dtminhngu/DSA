#include <bits/stdc++.h>
using namespace std;

int n, k;//n phần tử của mảng, k tập con cần chia
int a[25];
bool visited[25]; //Mảng đánh dấu phần tử nào đã nằm trong 1 giỏ để đảm bảo ko số nào bị chọn 2 lần
int target; // Tổng bắt buộc của mỗi tập con (target = total_sum / k)
bool found;//biến cờ báo hiệu đã tìm được cách chia hợp lệ hay chưa. Chỉ cần tìm thấy 1 cách đúng, toàn bộ các nhánh đệ quy còn lại sẽ dừng ngay.

// Hàm đệ quy quay lui
//k_current: Tập con thứ k
//current_sum: Tổng các số đã nhét vào tập con hiện 
void backtrack(int k_current, int current_sum, int start_idx) {
    if (found) return; 
    if (k_current == k - 1) {
        found = true;
        return;
    }
    // Khi tổng trong tập con thứ k = target -> chuyển sang giỏ kế tiếp (k+1)
    if (current_sum == target) {
        backtrack(k_current + 1, 0, 0);
        return;
    }
    //Tập con thứ k chưa đầy và vẫn đang nhặt thêm a[i]
    for (int i = start_idx; i < n; ++i) {
        if (!visited[i] && current_sum + a[i] <= target) {
            visited[i] = true; // Đánh dấu đã chọn phần tử i
            backtrack(k_current, current_sum + a[i], i + 1); // Đệ quy chọn tiếp
            visited[i] = false; // Quay lui (Backtrack): bỏ đánh dấu để thử nhánh khác       
            if (found) return;
        }
    }
}

void solve() {
    cin >> n >> k;
    int sum_total = 0; //là tổng tất cả các phần tử của mảng a
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        sum_total += a[i]; 
    }
    if (k > n || sum_total % k != 0) {// Loại nhanh trường hợp không chia đều được
        cout << 0 << "\n";
        return;
    }
    target = sum_total / k;
    for (int i = 0; i < n; ++i) {
        if (a[i] > target) {//chỉ cần có một số lớn hơn target thì đặt số đó vào giỏ nào cũng làm tràn tổng
            cout << 0 << "\n";
            return;
        }
    }
    sort(a, a + n, greater<int>());
    //Khởi tạo lại cho từng bộ test: memset(visited, 0, sizeof(visited)) đưa toàn bộ mảng đánh dấu về false, đặt found = false
    memset(visited, 0, sizeof(visited));
    found = false;
    backtrack(0, 0, 0);
    if (found) cout << 1 << "\n";
    else cout << 0 << "\n";
}

int main() {
    int t;
    cin >> t;
    while (t--) solve();
    return 0;
}