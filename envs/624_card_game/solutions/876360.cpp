#include<bits/stdc++.h>
using namespace std;
#define pir pair<int, int>
#define _S_ putchar(' ')
#define _N_ putchar('\n')
inline int read(){
	int x = 0, f = 1, c = getchar();
	while(!isdigit(c) && c ^ 45) c = getchar();
	if(!(c ^ 45)) f = 0, c = getchar();
	while(isdigit(c)) x = (x << 3) + (x << 1) + (c ^ 48), c = getchar();
	return (f ? x : -x);
}
void write(int x){
	if(x > 9) write(x / 10);
	putchar((x % 10) ^ 48);
}
inline void print(int x){
	if(x < 0) putchar(45), x = -x;
	write(x);
}
const int N = 1000005;
int n, m, t, ans = 1000000000;
struct node{
	int x, i;
	bool type;
}o[N << 1];
int cnt[N];  // cnt[i] of x \in {a_i, b_i} for x is in [l, r).
int cntt[3];
signed main(){
	n = read(), m = read();
	for(int i = 1; i <= n; i++) o[++t] = node{read(), i, 0};
	for(int i = 1; i <= n; i++) o[++t] = node{read(), i, 1};
	sort(o + 1, o + 1 + t, [](const node &i, const node &j){
		return i.x < j.x;
	});
	int l = 1, r = 1;  // [l, r)
	for(int i = 1; i <= n; i++) ++cntt[cnt[i] = 0];
	for(int A = n; l <= t; l++){
		while(r <= t && (A > m || cntt[0])){
			A -= (o[r].type == 0);
			--cntt[cnt[o[r].i]];
			++cnt[o[r].i];
			++cntt[cnt[o[r].i]];
			r++;
		}
		if(A <= m && !cntt[0]) ans = min(ans, o[r - 1].x - o[l].x);
		A += (o[l].type == 0);
		--cntt[cnt[o[l].i]];
		--cnt[o[l].i];
		++cntt[cnt[o[l].i]];
	}
	print(ans);
	return 0;
}
// the name of the music at submission time: 《》
// 考虑一次反转必然要使值域变小，不然没有意义。反转必然是左段和右段。
// 枚举 l, r，钦定 [1, l), (r, n] 反转，[l, r] 不反转。没啥前途。
// 这没切掉，计数确实差啊。看题解了。将 a, b 放一起排序，找子序列，要求子序列内最多有 m 个 b，求最小的左右差。
// 子序列不好做，找区间（区间内随意选，必然会有答案），要求区间内至少有 n - m 个 a（它们必选），同种 a, b 至少有一个，求最小的区间左右差。
// 即，区间外至多有 m 个 a，没有同种 a, b。双指针即可。
