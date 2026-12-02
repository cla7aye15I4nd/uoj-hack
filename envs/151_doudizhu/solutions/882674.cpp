#include <bits/stdc++.h>
using namespace std;

const int N = 30;  // 牌面值种类数量
int t, n;  // t: 测试用例数量, n: 每手牌的数量
int f[N][N][N][N];  // 记忆化数组，f[s][t][j][z]表示在给定牌型下的最小出牌次数
int wasd[4] = {0, 5, 3, 2};  // 不同牌型的最小连续长度：单顺5张，双顺3对，飞机2个三张
int a[N];  // 统计每种牌的数量，a[i]表示牌面值为i的牌有多少张
int b[N];  // 牌型转换数组，b[1]单牌数，b[2]对子数，b[3]三张数，b[4]炸弹数

// 辅助函数，返回两个整数中的较小值
int cmp(int a, int b)
{
    return a < b ? a : b;
}

// 深度优先搜索函数，计算在给定基本牌型下的最小出牌次数
// 参数说明：
// s: 单牌的数量
// t: 对子的数量
// j: 三张的数量
// z: 炸弹的数量
int dfs(int s, int t, int j, int z)
{
    // 如果这个状态已经计算过，直接返回结果
    if (~f[s][t][j][z])
    {
        return f[s][t][j][z];
    }
    
    int ans = 1e9;  // 初始化为一个很大的数
    
    // 策略1：拆分对子为两个单牌
    if (t)
    {
        ans = cmp(ans, dfs(s + 2, t - 1, j, z));
    }
    
    // 策略2：拆分三张为一个对子和一个单牌
    if (j)
    {
        ans = cmp(ans, dfs(s + 1, t + 1, j - 1, z));
    }
    
    // 策略3：拆分炸弹为一个三张和一个单牌
    if (z)
    {
        ans = cmp(ans, dfs(s + 1, t, j + 1, z - 1));
    }
    
    // 策略4：拆分炸弹为两个对子
    if (z)
    {
        ans = cmp(ans, dfs(s, t + 2, j, z - 1));
    }
    
    // 策略5：三带一（用三张带一个单牌）
    if (j && s)
    {
        ans = cmp(ans, dfs(s - 1, t, j - 1, z) + 1);
    }
    
    // 策略6：三带二（用三张带一个对子）
    if (j && t)
    {
        ans = cmp(ans, dfs(s, t - 1, j - 1, z) + 1);
    }
    
    // 策略7：四带二单（用炸弹带两个单牌）
    if (z && s > 1)
    {
        ans = cmp(ans, dfs(s - 2, t, j, z - 1) + 1);
    }
    
    // 策略8：四带二对（用炸弹带两个对子）
    if (z && t > 1)
    {
        ans = cmp(ans, dfs(s, t - 2, j, z - 1) + 1);
    }
    
    // 策略9：一手出完所有牌（每个单牌、对子、三张、炸弹都单独出）
    return f[s][t][j][z] = cmp(ans, s + t + j + z);
}

// 处理顺子、连对、飞机等特殊牌型
// 参数说明：step - 当前已经出的次数
int chupai(int step)
{
    int ans = 1e9;  // 初始化为一个很大的数
    int tot;  // 用于统计连续牌的数量
    
    // 处理三种特殊牌型：k=1单顺，k=2双顺，k=3飞机
    for (int k = 1; k <= 3; k++)
    {
        // 从3开始遍历，因为顺子从3开始（3,4,5,...）
        for (int i = 3; i <= 14; i++)
        {
            tot = 0;
            // 统计从i开始最多有多少张连续的牌
            for (int j = i; j <= 14; j++)
            {
                if (a[j] >= k)  // 如果当前牌有至少k张
                {
                    tot++;
                }
                else
                {
                    break;  // 不连续了，停止统计
                }
            }
            
            // 枚举所有可能的顺子长度
            for (int j = i + wasd[k] - 1; j <= i + tot - 1; j++)
            {
                // 移除这个顺子
                for (int l = i; l <= j; l++)
                {
                    a[l] -= k;
                }
                
                // 递归处理剩下的牌
                ans = cmp(ans, chupai(step + 1));
                
                // 恢复这个顺子，进行回溯
                for (int l = i; l <= j; l++)
                {
                    a[l] += k;
                }
            }
        }
    }
    
    // 统计剩余的牌型
    b[1] = b[2] = b[3] = b[4] = 0;  // 初始化牌型数组
    for (int i = 2; i <= 14; i++)  // 从2到A（14）统计
    {
        b[a[i]]++;  // 根据牌的数量统计牌型
    }
    
    // 处理大小王
    if (a[0] == 2)  // 如果有两张王（大小王）
    {
        // 可以当作一对王炸
        ans = cmp(ans, step + 1 + dfs(b[1], b[2], b[3], b[4]));
    }
    
    // 将王当作单牌处理
    b[1] += a[0];
    ans = cmp(ans, step + dfs(b[1], b[2], b[3], b[4]));
    
    return ans;
}

int main()
{
    // 输入测试用例数量和每手牌的数量
    cin >> t >> n;
    
    // 初始化记忆化数组
    memset(f, -1, sizeof(f));
    f[0][0][0][0] = 0;  // 基础情况：没有牌，需要0次出牌
    
    // 处理每个测试用例
    while (t--)
    {
        int u, v;  // u: 牌面值, v: 花色
        memset(a, 0, sizeof(a));  // 清空牌数统计
        
        // 输入n张牌
        for (int i = 1; i <= n; i++)
        {
            cin >> u >> v;
            a[u]++;  // 统计该牌面值的数量
        }
        
        // 将A（1）映射到14，便于处理顺子
        a[14] = a[1];
        
        // 计算最少出牌次数并输出
        cout << chupai(0) << endl;
    }
    
    return 0;
}
