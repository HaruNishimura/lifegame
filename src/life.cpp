#include <iostream>
#include <string>
#include <vector>
#include <exception>
#include <fstream>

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
void print_board(const vector<string>& borad){
    for(const string& line : borad) cout << line << endl;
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
    //盤面を表示
    print_board(board);
    return 0;
}