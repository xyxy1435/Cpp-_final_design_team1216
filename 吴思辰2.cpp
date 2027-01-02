#include<bits/stdc++.h>
using namespace std;

struct Book {
    int id;
    string name;
    string author;
    string press;
    double price;
    string borrower;
    int borrowed;
    Book *next;
};

Book *head;

// 把一个结点接到链表末尾
void append(Book *h, Book *p) {
    Book *q = h;
    while(q->next != NULL) {
        q = q->next;
    }
    q->next = p;
}

// 在链表 h 中按编号查找结点
Book* findIn(Book *h, int id) {
    Book *p = h->next;
    while(p != NULL) {
        if(p->id == id) return p;
        p = p->next;
    }
    return NULL;
}

// 在全部图书中按编号查找
Book* findBook(int id) {
    return findIn(head, id);
}

// 创建链表的头结点
void init() {
    head = new Book;
    head->next = NULL;
}

// 清空链表并释放所有图书
void clearList() {
    Book *p = head->next;
    while(p != NULL) {
        Book *q = p->next;
        delete p;
        p = q;
    }
    head->next = NULL;
}

// 统计一行里“|”的数量
int countPipe(string s) {
    int n = 0;
    for(int i = 0; i < (int)s.size(); i++) {
        if(s[i] == '|') n++;
    }
    return n;
}

// 取出用“|”分隔的第 k 个字段
string part(string s, int k) {
    int start = 0;
    for(int i = 0; i < k; i++) {
        int pos = (int)s.find('|', start);
        if(pos < 0) return "";
        start = pos + 1;
    }
    int end = (int)s.find('|', start);
    if(end < 0) end = (int)s.size();
    return s.substr(start, end - start);
}

// 输入文件名并加载图书数据
void loadBook() {
    string file;
    cout << "输入文件名：";
    cin >> file;
    ifstream fin(file);
    if(!fin) {
        cout << "打开文件失败" << endl;
        return;
    }
    string line;
    int num = 0;
    while(getline(fin, line)) {
        if(line.size() == 0) continue;
        string a0 = part(line, 0);
        string a1 = part(line, 1);
        string a2 = part(line, 2);
        string a3 = part(line, 3);
        string a4 = part(line, 4);
        string a5 = part(line, 5);
        string a6 = part(line, 6);
        int id, borrowed;
        double price;
        try {
            id = stoi(a0);
            price = stod(a4);
            borrowed = stoi(a6);
        } catch(...) {
            id = 0;
            price = 0;
            borrowed = 0;
        }
        Book *p = new Book;
        p->id = id;
        p->name = a1;
        p->author = a2;
        p->press = a3;
        p->price = price;
        p->borrower = a5;
        p->borrowed = borrowed;
        p->next = NULL;
        append(head, p);
        num++;
    }
    fin.close();
    cout << "已加载 " << num << " 本图书" << endl;
}

// 把图书数据保存到文件
void saveBook() {
    string file;
    cout << "输入文件名：";
    cin >> file;
    ofstream fout(file);
    if(!fout) {
        cout << "保存失败" << endl;
        return;
    }
    Book *p = head->next;
    while(p != NULL) {
        fout << p->id << "|" << p->name << "|" << p->author << "|" << p->press << "|" << p->price << "|" << p->borrower << "|" << p->borrowed << endl;
        p = p->next;
    }
    fout.close();
    cout << "保存成功" << endl;
}

// 显示一本书的信息
void showOne(Book *p) {
    cout << p->id << "\t" << p->name << "\t" << p->author << "\t" << p->press << "\t" << p->price << "\t";
    if(p->borrowed == 1) {
        cout << "已借出\t" << p->borrower << endl;
    } else {
        cout << "在馆\t-" << endl;
    }
}

// 显示全部图书
void show() {
    Book *p = head->next;
    if(p == NULL) {
        cout << "没有图书" << endl;
        return;
    }
    cout << "编号\t书名\t作者\t出版社\t价格\t状态\t借阅人" << endl;
    while(p != NULL) {
        showOne(p);
        p = p->next;
    }
}

// 按编号、书名、作者查询图书
void search() {
    int kind;
    cout << "1:按编号" << endl;
    cout << "请选择：";
    cin >> kind;
    if(kind == 1) {
        int id;
        cout << "输入编号：";
        cin >> id;
        Book *p = findBook(id);
        if(p == NULL) cout << "未找到" << endl;
        else showOne(p);
    } else {
        cout << "无效输入" << endl;
    }
}

// 新增一本图书
void addBook() {
    Book *p = new Book;
    cout << "输入编号：";
    cin >> p->id;
    if(findBook(p->id) != NULL) {
        cout << "编号已存在" << endl;
        delete p;
        return;
    }
    cin.ignore();
    cout << "输入书名：";
    getline(cin, p->name);
    cout << "输入作者：";
    getline(cin, p->author);
    cout << "输入出版社：";
    getline(cin, p->press);
    cout << "输入价格：";
    cin >> p->price;
    if(p->price < 0 || p->price > 10000000 || p->name == "" || p->author == "" || p->press == "") {
        cout << "输入不合法" << endl;
        delete p;
        return;
    }
    p->borrower = "";
    p->borrowed = 0;
    p->next = NULL;
    append(head, p);
    cout << "新增成功" << endl;
}

// 借阅一本图书
void borrowBook() {
    int id;
    cout << "输入编号：";
    cin >> id;
    Book *p = findBook(id);
    if(p == NULL) {
        cout << "未找到" << endl;
        return;
    }
    cin.ignore();
    cout << "输入借阅人：";
    getline(cin, p->borrower);
    p->borrowed = 1;
    cout << "借阅成功" << endl;
}

// 归还一本图书
void returnBook() {
    int id;
    cout << "输入编号：";
    cin >> id;
    Book *p = findBook(id);
    if(p == NULL) {
        cout << "未找到" << endl;
        return;
    }
    if(p->borrowed == 0) {
        cout << "这本书没有借出" << endl;
        return;
    }
    p->borrowed = 0;
    p->borrower = "";
    cout << "归还成功" << endl;
}

// 显示菜单并循环处理用户的操作
int main() {
    system("chcp 65001>nul");
    init();
    int n;
    for(;;) {
        cout << "1:加载图书" << endl;
        cout << "2:显示图书" << endl;
        cout << "3:保存图书" << endl;
        cout << "4:查询图书" << endl;
        cout << "5:新增图书" << endl;
        cout << "6:借阅图书" << endl;
        cout << "7:归还图书" << endl;
        cout << "0:退出" << endl;
        cout << "请选择：" << endl;
        cin >> n;
        if(n == 1) {
            loadBook();
        }
        else if(n == 2) {
            show();
        }
        else if(n == 3) {
            saveBook();
        }
        else if(n == 4) {
            search();
        }
        else if(n == 5) {
            addBook();
        }
        else if(n == 6) {
            borrowBook();
        }
        else if(n == 7) {
            returnBook();
        }
        else if(n == 0) {
            clearList();
            cout << "退出" << endl;
            break;
        }
        else {
            cout << "无效输入" << endl;
        }
    }
    return 0;
}
