// Source : 
#include <bits/stdc++.h>
using namespace std;

#define FOR(i,a,b) for (int i=(a),_b=(b);i<=_b;i=i+1)
#define FORD(i,b,a) for (int i=(b),_a=(a);i>=_a;i=i-1)
#define REP(i,n) for (int i=0,_n=(n);i<_n;i=i+1)
#define FORE(i,v) for (__typeof((v).begin()) i=(v).begin();i!=(v).end();i++)
#define ALL(v) (v).begin(),(v).end()
#define ll   long long
#define pb   push_back
#define mp   make_pair
#define pii  pair<int,int>
#define fi   first
#define se   second
#define ve   vector
#define vi   ve<int>
#define vll  ve<ll>
#define el   '\n'
#define MASK(i) (1LL<<(i))
#define BIT(x,i) (((x)>>(i))&1)
#define __builtin_popcount __builtin_popcountll
template<class T> bool minimize(T &a, T b){ return (a > (b) ? a = (b), 1 : 0); }
template<class T> bool maximize(T &a, T b){ return (a < (b) ? a = (b), 1 : 0); }
template<class T> T Abs(const T &x) { return (x<0?-x:x);}

const int N = 1e5 + 5;
const int LG = 17;
const ll INF = 1e17 + 7;
const int inf = 1e9 + 7;
const int MOD = 1e9 + 7;

int n, m;
struct Edge{
	int u, v, w, i;
	bool operator < (const Edge& other) const{
		return w < other.w;
	} 
} e[N];

struct LinkCutTree{
	int child[2 * N][2];
	int par[2 * N], sz[2 * N], maxID[2 * N];
	bool rev[2 * N];
	ll val[2 * N], sum[2 * N], maxVal[2 * N];

	void build(int n){
		FOR(i, 1, n){
			child[i][0] = child[i][1] = 0;
			par[i] = sz[i] = maxID[i] = 0;
			val[i] = sum[i] = maxVal[i] = 0;
			rev[i] = false;
		}
	}
	void initNode(const int& u, const ll& value){
		val[u] = sum[u] = maxVal[u] = value;
		maxID[u] = u; sz[u] = 1;
	}
	bool isRoot(int u){
		return child[par[u]][0] != u && child[par[u]][1] != u;
	}
	void pushUp(int x){
		// Lazily updating info of node x
		int l = child[x][0], r = child[x][1];
		sz[x] = sz[l] + sz[r] + 1;
		sum[x] = sum[l] + sum[r] + val[x];

		maxVal[x] = val[x]; maxID[x] = x;
		if (l && maxVal[l] > maxVal[x]){
			maxVal[x] = maxVal[l];
			maxID[x] = maxID[l]; 
		}
		if (r && maxVal[r] > maxVal[x]){
			maxVal[x] = maxVal[r];
			maxID[x] = maxID[r];
		}
	}
	void applyRev(int x){
		if (!x) return;
		swap(child[x][0], child[x][1]);
		rev[x] = !rev[x];
	}
	void pushDown(int x){
		if (rev[x]){
			applyRev(child[x][0]);
			applyRev(child[x][1]);
			rev[x] = false;
		}
	}
	void rotate(int x){
	    int y = par[x], z = par[y];      // y = cha của x, z = ông của x

	    int k = (child[y][1] == x);      // k = 1 nếu x là con phải của y, 0 nếu là con trái

	    // Bước 1: nối z với x (thay y bằng x làm con của z)
	    // Chỉ làm nếu y không phải gốc splay. Nếu y là gốc thì z chỉ là
	    // path-parent, z không coi y là con nên không được sửa child[z].
	    if (!isRoot(y))
	        child[z][child[z][1] == y] = x;
	    par[x] = z;                      // x thừa hưởng cha của y (kể cả path-parent)

	    // Bước 2: con "ngược phía" của x trở thành con của y
	    // Nếu x là con trái (k=0) thì con phải của x (k^1=1) được gán sang
	    // làm con trái của y, vì giá trị của nó nằm giữa x và y.
	    child[y][k] = child[x][k ^ 1];
	    if (child[x][k ^ 1])
	        par[child[x][k ^ 1]] = y;    // cập nhật cha cho nút vừa chuyển

	    // Bước 3: y trở thành con của x, ở phía ngược với phía x từng đứng
	    child[x][k ^ 1] = y;
	    par[y] = x;

	    // Bước 4: cập nhật thông tin từ dưới lên: y (nay là con) trước, x sau
	    pushUp(y);
	    pushUp(x);
	}
	void pushAll(int x){
		if (!isRoot(x)) pushAll(par[x]);
		pushDown(x);
	}
	void splay(int x){
	    pushAll(x);                         // đẩy lazy trên đường từ gốc splay tới x

	    while (!isRoot(x)) {                // lặp đến khi x thành gốc splay
	        int y = par[x], z = par[y];     // y = cha, z = ông

	        if (!isRoot(y)) {               // x có ông thật sự trong cùng cây splay
	            if ((child[y][1] == x) == (child[z][1] == y))
	                rotate(y);              // zig-zig: x và y cùng phía → xoay y trước
	            else
	                rotate(x);              // zig-zag: khác phía → xoay x trước
	        }
	        rotate(x);                      // bước cuối: xoay x lên trên y
	    }
	}

	// Trả về đỉnh cuối cùng được splay (dùng để tìm LCA khi gốc cố định)
	int access(int x){
		int last = 0;
		for(int y = x; y; y = par[y]){
			splay(y); child[y][1] = last;
			pushUp(y); last = y;
		}
		splay(x); return last;
	}
	void makeRoot(int u){
		access(u); applyRev(u);
	}
	int findRoot(int u){
		access(u);
		while(true){
			pushDown(u);
			if (!child[u][0]) break;
			u = child[u][0];
		}
		// Bắt buộc splay để giữ độ phức tạp khấu hao O(log N)
		splay(u); return u;
	}
	// Cô lập đường đi u <-> v vào Splay Tree có gốc tại v
	void split(int u, int v){
		makeRoot(u); access(v);
	}
	bool connected(int u, int v){
		return findRoot(u) == findRoot(v);
	}
	bool link(int u, int v){
		makeRoot(u);
		if (findRoot(v) == u) return false; // đã liên thông
		par[u] = v; return true;
	}
	bool cut(int u, int v){
		split(u, v);
		if (child[v][0] != u || child[u][1] != 0) return false;
		child[v][0] = par[u] = 0;
		pushUp(v); return true;
	}
	void updatePoint(int u, ll newVal){
		splay(u); val[u] = newVal;
		pushUp(u);
	}
} lct;

namespace LCTApp{

    vector <char> inForest;   // inForest[i] = 1 nếu cạnh i đang nằm trong rừng LCT
    inline int eNode(int i){
    	// nút ảo của cạnh i
    	return n + i;
    }   

    // ---------- Khởi tạo ----------
    // Dựng rừng bao trùm bằng cách link lần lượt các cạnh; cạnh tạo chu trình bị bỏ qua
    // (link trả false vì hai đầu đã liên thông).
    // Với MST: sort cạnh theo trọng số trước khi gọi.
    void build() { // edges đánh số 1..m (edges[0] bỏ trống)
        inForest.assign(m + 1, 0);
        lct.build(n + m);

        FOR(i, 1, n) lct.initNode(i, 0);
        FOR(i, 1, m) lct.initNode(eNode(i), e[i].w);

        FOR(i, 1, m){
            if (e[i].u == e[i].v) continue;           // khuyên
            if (lct.connected(e[i].u, e[i].v)) continue; // tạo chu trình
            lct.link(e[i].u, eNode(i));
            lct.link(eNode(i), e[i].v);
            inForest[i] = 1;
        }
    }

    // ---------- Truy vấn cơ bản ----------
    bool connected(int u, int v){
    	return lct.connected(u, v);
    }

    // Tổng trọng số cạnh trên đường u-v (cây phải liên thông)
    ll queryPathSum(int u, int v){
        if (!lct.connected(u, v)) return -1;
        lct.split(u, v);
        return lct.sum[v];
    }

    // {trọng số cạnh lớn nhất, chỉ số cạnh 1..m}; {-1, 0} nếu không có cạnh nào
    pair<ll, int> queryMaxEdge(int u, int v){
        if (u == v || !lct.connected(u, v)) return {-1, 0};
        lct.split(u, v);
        return mp(lct.maxVal[v], lct.maxID[v] - n);
    }

    // Số đỉnh gốc trên đường u-v (tính cả u, v); 0 nếu không liên thông.
    // Đường gồm k đỉnh và k-1 cạnh -> sz = k + (k-1) = 2k-1.
    int countVertices(int u, int v) {
        if (!lct.connected(u, v)) return 0;
        lct.split(u, v);
        return (lct.sz[v] + 1) / 2;
    }

    // Số cạnh trên đường u-v (khoảng cách); -1 nếu không liên thông
    int countEdges(int u, int v) {
        if (!lct.connected(u, v)) return -1;
        lct.split(u, v);
        return (lct.sz[v] - 1) / 2;
    }

    // LCA(u, v) khi cây được treo tại gốc r. Trả 0 nếu u, v, r không cùng cây.
    // Sau makeRoot(r) và access(u), access(v) trả về nút cuối cùng nhảy qua path-parent
    // chính là LCA. Nút này luôn là đỉnh gốc vì chỉ đỉnh gốc mới rẽ nhánh.
    int LCA(int r, int u, int v) {
        if (!lct.connected(r, u) || !lct.connected(r, v)) return 0;
        lct.makeRoot(r); lct.access(u);
        return lct.access(v);
    }

    // ---------- Cập nhật ----------
    // Đổi trọng số cạnh i (cạnh phải đang nằm trong rừng, hoặc ít nhất node đã khởi tạo)
    void updateEdge(int i, ll w) {
        e[i].w = w;
        lct.updatePoint(eNode(i), w);
    }

    // Link cạnh i vào rừng nếu hai đầu chưa liên thông
    bool addEdge(int i) {
        int u = e[i].u, v = e[i].v;
        if (u == v || inForest[i] || lct.connected(u, v)) return false;
        lct.initNode(eNode(i), e[i].w);  // nút cô lập nên reset an toàn
        lct.link(u, eNode(i));
        lct.link(eNode(i), v);
        inForest[i] = 1;
        return true;
    }

    // Gỡ cạnh i khỏi rừng
    bool removeEdge(int i) {
        if (!inForest[i]) return false;
        lct.cut(e[i].u, eNode(i));
        lct.cut(eNode(i), e[i].v);
        inForest[i] = 0;
        return true;
    }

    // ---------- MST động (chỉ thêm cạnh) ----------
    // Thêm cạnh i vào rừng khung nhỏ nhất:
    //  - chưa liên thông: nối luôn;
    //  - đã liên thông: tìm cạnh nặng nhất trên đường u-v; nếu nặng hơn w[i] thì thay.
    // Trả true nếu cạnh i vào được rừng.
    bool addEdgeMST(int i) {
        int u = e[i].u, v = e[i].v;
        if (u == v) return false;
        if (!lct.connected(u, v)) return addEdge(i);

        auto [mw, id] = queryMaxEdge(u, v);
        if (mw <= e[i].w) return false;   // cạnh mới không tốt hơn
        removeEdge(id);
        return addEdge(i);
    }

    // Tổng trọng số rừng hiện tại
    ll forestWeight() {
        ll s = 0;
        FOR(i, 1, m) if (inForest[i]) s += e[i].w;
        return s;
    }
}

signed main(){
 	ios_base::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);

	#define NAME "TASK"
	if (fopen(NAME".inp", "r")){
		freopen(NAME".inp", "r", stdin);
   		freopen(NAME".out", "w", stdout);
	}

	bool multiTest = 0;
	int numTest = 1;

	if (multiTest) cin >> numTest;
	while(numTest--){
		
	}

	cerr << "\nTime used: " << clock() << "ms\n";
	return 0;
}