//#127. 【NOI2015】程序自动分析

// 约束 0 相等 1 不相等 如果unite 过程中返回位false 就是有问题 NO 带权并查集

#include<iostream>
#include<vector>
#include<numeric>
#include<algorithm>

const int N = 1000010;

struct dsu {
	std::vector<size_t>pa, size;

	explicit dsu(size_t size_) :pa(size_), size(size_, 1) {
		std::iota(pa.begin(), pa.end(), 0);
	}

	size_t find(size_t x) { return pa[x] == x ? x : find(pa[x]);}

	void unite(size_t x, size_t y) {
		x = find(x), y = find(y);
		if (x == y)return;
		if (size[x] < size[y])std::swap(x, y);
		pa[y] = x;
		size[x] += size[y];
	}
};

struct  Node{
	int x, y, e;
}a[N];

bool cmp(Node& a, Node& b) {
	return a.e > b.e;
}

int main() {
	int t;
	std::cin >> t;
	for (; t; --t) {
		int n;
		bool res = true;
		std::cin >> n;
		std::vector<int> alls;
		for (int i = 1; i <= n; i++) {
			std::cin >> a[i].x >> a[i].y >> a[i].e;
			alls.push_back(a[i].x), alls.push_back(a[i].y);
		}
		//离散化  
		sort(alls.begin(), alls.end());
		alls.erase(std::unique(alls.begin(), alls.end()), alls.end());//完成去重

		for (int i = 1; i <=n; i++) {
			a[i].x = std::lower_bound(alls.begin(), alls.end(), a[i].x) - alls.begin();
			a[i].y = std::lower_bound(alls.begin(), alls.end(), a[i].y) - alls.begin();
		}//完成离散化 下标变成 1 2 3 4 离散映射啊！

		std::sort(a + 1, a + 1 + n, cmp);// x>y 从大到小 和默认的升序不同

		//开始分了
		dsu d(2 * n+1);
		for (int i = 1; i <= n; i++) {
			if (a[i].e)d.unite(a[i].x, a[i].y);
			else {
				if (d.find(a[i].x) == d.find(a[i].y)) {
					res = false;
					break;
				}
			}
		}
		if (res)std::cout << "YES" << std::endl;
		else std::cout << "NO" << std::endl;
	}

	

	return 0;
}
