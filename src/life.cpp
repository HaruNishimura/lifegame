#include <iostream>
#include <string>
#include <vector>
#include <exception>
#include <fstream>
#include <thread>
#include <chrono>

using namespace std;

void print_usage()
{
    cerr << "usage: life FILE GENERATIONS [--wrap]" << endl;
}
// 引数をチェックする関数、順序は固定（簡単のため）
bool parse_arg(int argc, char *argv[], string &file, int &gen, bool &wrap)
{
    // 引数の数を確認、3か4でなければ、不整合
    if (argc != 3 && argc != 4)
        return false;
    string temp_file;
    bool temp_wrap = false;
    int temp_gen = 0;

    // 最初の引数はファイルとして扱う。
    string s = argv[1];
    temp_file = s;

    // 次の引数は世代数、int型に変換できないなら、エラー
    s = argv[2];
    try
    {
        temp_gen = stoi(s);
    }
    catch (exception &e)
    {
        return false;
    }
    // また0未満ならエラーをかえす
    if (temp_gen < 0)
        return false;

    // wrapかどうかを判定、そうでないなら無効な引数
    if (argc == 4)
    {
        s = argv[3];
        if (s == "--wrap")
            temp_wrap = true;
        else
            return false;
    }

    // ここまで正常なら有効な引数なので、値を上書きしてリターン
    file = temp_file;
    gen = temp_gen;
    wrap = temp_wrap;
    return true;
}
//盤面を表示する関数
void print_board(const vector<string>& board){
    for(const string& line : board) cout << line << endl;
}

//周囲８マスのうち、生存マスの数を返す関数
int count_neighbors(const vector<string>& board, int i, int j, bool wrap){
    int life_cnt = 0;
    //盤面の高さと幅
    int H = board.size();
    int W = board[0].size();
    for(int di = -1;di <= 1; di++){
        for(int dj = -1; dj <= 1; dj++){
            //自身はカウントしない
            if(dj == 0 && di == 0) continue;
            //wrapが有効なとき、循環するように設定
            int ref_i = i+di, ref_j = j+dj;
            if(wrap) ref_i = (ref_i + H) % H, ref_j = (ref_j + W) % W;
            //カウント先が盤面内に収まるか判定
            if(0 <= ref_i && ref_i < H && 0 <= ref_j && ref_j < W && board[ref_i][ref_j] == '#') life_cnt++;
        }
    }
    return life_cnt;
}

//新しい盤面をつくる関数
vector<string> step(const vector<string>& board, bool wrap){
    int H = board.size(), W = board[0].size();
    //コンストラクタで、同じベクトル型を指定して、コピーを作成
    vector<string> new_board(board);
    //i,j番目のマスの生存マスの隣接数を数えて、当該のマスが生存しているかどうかを判定する
    for(int i = 0; i < H; i++){
        for(int j = 0; j < W; j++){
            bool is_alive = board[i][j] == '#';
            int cnt = count_neighbors(board,i,j,wrap);
            if ((cnt == 2 || cnt == 3) && is_alive) new_board[i][j] = '#';
            else if(cnt == 3 && !is_alive) new_board[i][j] = '#';
            else new_board[i][j] = '.';
        }
    }
    return new_board;
}

int main(int argc, char *argv[])
{
    int gen;
    string file;
    bool wrap;
    if (!parse_arg(argc, argv, file, gen, wrap))
    {
        print_usage();
        return 1;
    }
    //cout << "FILE: " << file << " gen: " << gen << " wrap:" << wrap << endl;
    //ファイルをひらく開けないならエラー
    ifstream fin(file);
    if(!fin){
        cerr << "error: cannot open " << file << endl;
        return 1;
    } 

    //入力ファイルから入力を取得する。
    int H,W;
    fin >> H >> W;
    //盤面データを取得
    vector<string> board(H,"");
    for(int i = 0; i < H; i++) fin >> board[i];
    cout << "\033[2J\033[3J\033[H" << flush;
    print_board(board);
    //すべての世代の盤面を表示
    for(int i = 0; i < gen; i++){
        //盤面を更新
        board = step(board,wrap);
        //スレッドスリープ
        this_thread::sleep_for(chrono::milliseconds(100));
        //画面を更新
        cout << "\033[2J\033[3J\033[H" << flush;
        print_board(board);
    }
    return 0;
}