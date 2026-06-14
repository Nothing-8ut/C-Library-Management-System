#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>
#define MAX 100

// 定义用户结构体
typedef struct
{
    char account[MAX];
    char password[MAX];
    int is_admin;
} User;

// 定义图书结构体
typedef struct
{
    int id;
    char name[MAX];
    char category[MAX];
    char publisher[MAX];
    char author[MAX];
    char publish_date[MAX];
    char location[MAX];
    int is_borrowed;
    char borrower[MAX];
} Book;



// 全局用户数组及相关变量
User users[MAX];  // 假设最多存储100个用户，可根据实际需求调整大小
int numUsers = 0;

// 全局图书数组及相关变量
Book books[MAX];  // 假设最多存储100本书，可根据实际需求调整大小
int numBooks = 0;



// 用户注册
void registerUser();
// 用户登录
User *login();
// 添加图书
void AddBook();
// 修改图书信息
void modifyBook();
// 删除图书
void deleteBook();
// 根据编号或书名查找图书
void searchBookByIdOrName();
// 根据作者或出版社查找图书
void searchBookByAuthorOrPublisher();
// 普通用户借阅图书
void borrowBook(User *user);
// 管理员查看借阅情况
void viewBorrowedBooks();
// 管理员任命用户为管理员
void appointAdmin();
// 从文件中读取用户数据
void loadUsersFromFile();
// 从文件中读取图书数据
void loadBooksFromFile();
// 注销账号
void deleteUser(User *current_user);
// 将用户数据保存到文件
void saveUsersToFile();
// 将图书数据保存到文件
void saveBooksToFile();
// 检查是否已存在admin账号，不存在则创建默认的admin管理员账号
void is_admin_exist();
// 添加默认的十本书
void is_book_exist();


char zhu[]=
{
    "******************************\n"
    "*******图书信息管理系统*******\n"
    "******************************\n"
    "*                            *\n"
    "*           *1注册           *\n"
    "*                            *\n"
    "*           *2登录           *\n"
    "*                            *\n"
    "*         *0.退出系统        *\n"
    "*                            *\n"
    "******************************\n"
};
char menu_user[]=
{
    "**********************************\n"
    "*********  你好！游客！  *********\n"
    "**********************************\n"
    "*  *1.根据编号或书名查找图书     *\n"
    "*  *2.根据作者或出版社查找图书   *\n"
    "*  *3.借阅图书                   *\n"
    "*  *8.返回主界面                 *\n"
    "*  *9.注销账号                   *\n"
    "*  *0.保存并退出程序             *\n"
    "**********************************\n"
};
char menu_admin[]=
{
    "***********************************\n"
    "*********  你好！管理员！ *********\n"
    "***********************************\n"
    "*   *1.根据编号或书名查找图书     *\n"
    "*   *2.根据作者或出版社查找图书   *\n"
    "*   *3.查看借阅情况               *\n"
    "*   *4.添加图书信息               *\n"
    "*   *5.修改图书信息               *\n"
    "*   *6.删除图书信息               *\n"
    "*   *7.任命管理员                 *\n"
    "*   *8.返回主界面                 *\n"
    "*   *9.注销账号                   *\n"
    "*   *0.保存并退出程序             *\n"
    "***********************************\n"
};






int main()                   //那森巴特
{
    loadUsersFromFile();            // 先从文件中加载用户和图书数据
    loadBooksFromFile();

    is_admin_exist();               // 检查是否已存在admin账号，不存在则创建默认的admin管理员账号
    is_book_exist();                // 添加默认的十本书

    int choice;
    User *current_user = NULL;      // 指针指向“当前用户”

    do
    {
        if (current_user == NULL)
        {
            printf("%s\n请输入您的选择：\n",zhu);
        }
        else if (current_user->is_admin)
        {
            printf("%s\n请输入您的选择：\n",menu_admin);

        }
        else
        {
            printf("%s\n请输入您的选择：\n",menu_user);
        }
        scanf("%d", &choice);                           // 输入选择

        switch (choice)                                // 根据选择作出回应
        {
        case 1:
            system("cls");
            if (current_user == NULL)
            {
                registerUser();
            }
            else if (current_user->is_admin)
            {
                searchBookByIdOrName();
            }
            else
            {
                searchBookByIdOrName();
            }
            break;
        case 2:
            system("cls");
            if (current_user == NULL)
            {
                current_user = login();
                if (current_user == NULL)
                {
                    printf("登录失败，请检查账号和密码!\n");
                }
            }
            else if (current_user->is_admin)
            {
                searchBookByAuthorOrPublisher();
            }
            else
            {
                searchBookByAuthorOrPublisher();
            }
            break;
        case 3:
            system("cls");
            if (current_user!= NULL &&!current_user->is_admin)
            {
                borrowBook(current_user);
            }
            else if (current_user!= NULL && current_user->is_admin)
            {
                viewBorrowedBooks();
            }
            break;
        case 4:
            system("cls");
            if (current_user!= NULL && current_user->is_admin)
            {
                AddBook();
            }
            break;
        case 5:
            system("cls");
            if (current_user!= NULL && current_user->is_admin)
            {
                modifyBook();
            }
            break;
        case 6:
            system("cls");
            if (current_user!= NULL && current_user->is_admin)
            {
                deleteBook();
            }
            break;
        case 7:
            system("cls");
            if (current_user!= NULL && current_user->is_admin)
            {
                appointAdmin();
            }
        case 8:
            system("cls");
            current_user = NULL;
            break;
        case 9:
            system("cls");
            if (current_user!= NULL)
            {
                deleteUser(current_user);
                current_user = NULL;
            }
            break;
        case 0:
            system("cls");
            // 退出前保存数据
            saveUsersToFile();
            saveBooksToFile();
            printf("****************************************\n");
            printf("**读万卷书，行万里路！欢迎您下次再来！**\n");
            printf("****************************************\n");
            system("pause");
            break;
        default:
            printf("无效的选择，请重新输入。\n");
        }
    }
    while (choice!= 0);

    return 0;
}






// 从文件中读取用户数据
void loadUsersFromFile()
{
    FILE *fp = fopen("users.dat", "rb");
    if (fp == NULL)
    {
        // 文件不存在，可视为首次运行，无需报错，直接返回
        return;
    }
    fread(&numUsers, sizeof(int), 1, fp);
    if (numUsers > 100)
    {
        // 防止读取超出数组范围，可根据实际情况做更合理处理，这里简单打印错误并返回
        printf("用户数据文件可能损坏，数据量超出预期。\n");
        fclose(fp);
        return;
    }
    fread(users, sizeof(User), numUsers, fp);
    fclose(fp);
}


// 从文件中读取图书数据
void loadBooksFromFile()
{
    FILE *fp = fopen("books.dat", "rb");
    if (fp == NULL)
    {
        // 文件不存在，可视为首次运行，无需报错，直接返回
        return;
    }
    fread(&numBooks, sizeof(int), 1, fp);
    if (numBooks > MAX)
    {
        // 防止读取超出数组范围，可根据实际情况做更合理处理，这里简单打印错误并返回
        printf("图书数据文件可能损坏，数据量超出预期。\n");
        fclose(fp);
        return;
    }
    fread(books, sizeof(Book), numBooks, fp);
    fclose(fp);
}


// 用户注册
void registerUser()
{
    User new_user;
    char password_confirm[MAX];
    char username[MAX];

    printf("请输入账号：");
    scanf("%s", new_user.account);
    printf("请输入密码：");
    scanf("%s", new_user.password);
    printf("请确认密码：");
    scanf("%s", password_confirm);

    // 检查用户名是否重复
    int is_username_exist = 0;
    for (int i = 0; i < numUsers; i++)
    {
        if (strcmp(users[i].account, new_user.account) == 0)
        {
            is_username_exist = 1;
            break;
        }
    }

    if (is_username_exist)
    {
        printf("用户名已存在，注册失败，请换个用户名\n2秒后自动返回主菜单！\n");
        Sleep(2000);
        system("cls");
        return;
    }

    if (strcmp(new_user.password, password_confirm) == 0)
    {
        new_user.is_admin = 0;
        users[numUsers++] = new_user;
        printf("注册成功！\n2秒后自动返回主菜单！\n");
        Sleep(2000);
        system("cls");
    }
    else
    {
        printf("密码不一致，注册失败。\n2秒后自动返回主菜单！\n");
        Sleep(2000);
        system("cls");
    }
}


// 用户登录
User *login()
{
    char account[MAX];
    char password[MAX];
    printf("请输入账号：");
    scanf("%s", account);
    printf("请输入密码：");
    scanf("%s", password);

    for (int i = 0; i < numUsers; i++)
    {
        if (strcmp(users[i].account, account) == 0 && strcmp(users[i].password, password) == 0)
        {
            system("cls");
            printf("登陆成功！\n");
            return &users[i];
        }
    }
    printf("账号或密码有误!\n2秒后返回主菜单！\n");
    Sleep(2000);
    system("cls");
    return NULL;
}


// 添加图书函数
void AddBook()
{
    printf("请输入图书编号：\n");
    scanf("%d", &books[numBooks].id);
    printf("请输入书名：\n");
    scanf("%s", books[numBooks].name);
    printf("请输入类别：\n");
    scanf("%s", books[numBooks].category);
    printf("请输入出版社：\n");
    scanf("%s", books[numBooks].publisher);
    printf("请输入作者：\n");
    scanf("%s", books[numBooks].author);
    printf("请输入出版日期：\n");
    scanf("%s", books[numBooks].publish_date);
    printf("请输入存放位置：\n");
    scanf("%s", books[numBooks].location);
    books[numBooks].is_borrowed = 0;  // 新书默认未借出
    numBooks++;
    printf("添加书籍成功！\n2秒后返回菜单！\n");
    Sleep(2000);
    system("cls");
}


// 修改图书信息
void modifyBook()
{
    int book_id;
    printf("请输入要修改信息的图书编号：");
    scanf("%d", &book_id);
    for (int i = 0; i < numBooks; i++)
    {
        if (books[i].id == book_id)
        {
            printf("请输入新的书名（原书名：%s）：", books[i].name);
            scanf("%s", books[i].name);
            printf("请输入新的类别（原类别：%s）：", books[i].category);
            scanf("%s", books[i].category);
            printf("请输入新的出版社（原出版社：%s）：", books[i].publisher);
            scanf("%s", books[i].publisher);
            printf("请输入新的作者（原作者：%s）：", books[i].author);
            scanf("%s", books[i].author);
            printf("请输入新的出版日期（原出版日期：%s）：", books[i].publish_date);
            scanf("%s", books[i].publish_date);
            printf("请输入新的存放位置（原存放位置：%s）：", books[i].location);
            scanf("%s", books[i].location);
            printf("图书信息修改成功！\n2秒后返回菜单！\n");
            Sleep(2000);
            system("cls");
            return;
        }
    }
    printf("未找到对应编号的图书，修改失败!\n2秒后返回菜单！\n");
    Sleep(2000);
    system("cls");
}


// 删除图书
void deleteBook()
{
    int book_id;
    printf("请输入要删除的图书编号：");
    scanf("%d", &book_id);
    int found_index = -1;
    for (int i = 0; i < numBooks; i++)
    {
        if (books[i].id == book_id)
        {
            found_index = i;
            break;
        }
    }
    if (found_index!= -1)
    {
        // 将后面的图书信息往前覆盖要删除的图书信息
        for (int i = found_index; i < numBooks - 1; i++)
        {
            books[i] = books[i + 1];
        }
        numBooks--;
        printf("图书删除成功！\n2秒后返回菜单！\n");
        Sleep(2000);
        system("cls");
    }
    else
    {
        printf("未找到对应编号的图书，删除失败!\n2秒后返回菜单！\n");
        Sleep(2000);
        system("cls");
    }
}


// 根据编号或书名查找图书
void searchBookByIdOrName()
{
    char search_key[MAX];
    printf("请输入要查找的图书编号或书名：");
    scanf("%s", search_key);
    printf("****************************************\n");
    int found = 0;  // 用于标记是否找到图书
    for (int i = 0; i < numBooks; i++)
    {
        if (books[i].id == atoi(search_key) || strcmp(books[i].name, search_key) == 0)
        {
            printf("图书编号：%d\n", books[i].id);
            printf("图书名称：%s\n", books[i].name);
            printf("类别：%s\n", books[i].category);
            printf("出版社：%s\n", books[i].publisher);
            printf("作者：%s\n", books[i].author);
            printf("出版日期：%s\n", books[i].publish_date);
            printf("存放位置：%s\n", books[i].location);
            printf("是否借出：%s\n", books[i].is_borrowed? "是" : "否");
            if (books[i].is_borrowed)
            {
                printf("借阅者：%s\n", books[i].borrower);
            }
            printf("****************************************\n");

            found = 1;  // 找到图书后标记为1
        }
    }
    if (!found)
    {
        printf("未找到符合条件的图书，请检查输入信息。\n");
    }
    printf("\n");
    system("pause");
    system("cls");
}


// 根据作者或出版社查找图书
void searchBookByAuthorOrPublisher()
{
    char search_key[MAX];
    printf("请输入要查找的作者或出版社：");
    scanf("%s", search_key);
    printf("****************************************\n");
    int found = 0;  // 用于标记是否找到图书
    for (int i = 0; i < numBooks; i++)
    {
        if (strcmp(books[i].author, search_key) == 0 || strcmp(books[i].publisher, search_key) == 0)
        {
            printf("图书编号：%d\n", books[i].id);
            printf("图书名称：%s\n", books[i].name);
            printf("类别：%s\n", books[i].category);
            printf("出版社：%s\n", books[i].publisher);
            printf("作者：%s\n", books[i].author);
            printf("出版日期：%s\n", books[i].publish_date);
            printf("存放位置：%s\n", books[i].location);
            printf("是否借出：%s\n", books[i].is_borrowed? "是" : "否");
            if (books[i].is_borrowed)
            {
                printf("借阅者：%s\n", books[i].borrower);
            }
            printf("****************************************\n");
            found = 1;  // 找到图书后标记为1
        }
    }
    if (!found)
    {
        printf("未找到符合条件的图书，请检查输入信息。\n");
    }
    printf("\n");
    system("pause");
    system("cls");
}


// 普通用户借阅图书
void borrowBook(User *user)
{
    int book_id;
    printf("请输入要借阅的图书编号：");
    scanf("%d", &book_id);

    for (int i = 0; i < numBooks; i++)
    {
        if (books[i].id == book_id && books[i].is_borrowed == 0)
        {
            books[i].is_borrowed = 1;
            strcpy(books[i].borrower, user->account);
            printf("借阅成功！\n2秒后返回主菜单！\n");
            Sleep(2000);
            system("cls");
        }
        else if (books[i].id == book_id && books[i].is_borrowed == 1)
        {
            printf("这本书已经被借走了!\n");
            system("pause");
            system("cls");
        }
    }
}


// 管理员查看借阅情况
void viewBorrowedBooks()
{
    printf("已借出的图书：\n");
    int flag=1;
    for (int i = 0; i < numBooks; i++)
    {
        if (books[i].is_borrowed == 1)
        {
            flag=0;
            printf("****************************************\n");
            printf("图书编号：%d\n", books[i].id);
            printf("图书名称：%s\n", books[i].name);
            printf("类别：%s\n", books[i].category);
            printf("出版社：%s\n", books[i].publisher);
            printf("作者：%s\n", books[i].author);
            printf("出版日期：%s\n", books[i].publish_date);
            printf("存放位置：%s\n", books[i].location);
            printf("是否借出：%s\n", books[i].is_borrowed? "是" : "否");
            if (books[i].is_borrowed)
            {
                printf("借阅者：%s\n", books[i].borrower);
            }
        }
    }
    if(flag)
        printf("暂无\n");
    printf("****************************************\n\n");
    system("pause");
    system("cls");
}


// 管理员任命用户为管理员
void appointAdmin()
{
    char account[MAX];
    printf("请输入要任命为管理员的账号：");
    scanf("%s", account);

    for (int i = 0; i < numUsers; i++)
    {
        if (strcmp(users[i].account, account) == 0)
        {
            users[i].is_admin = 1;
            printf("%s现在是管理员了!\n", account);
            return ;
        }
    }
    printf("用户不存在。\n");
}


// 将用户数据保存到文件
void saveUsersToFile()
{
    FILE *fp;
    fp = fopen("users.dat", "wb");
    if (fp == NULL)
    {
        perror("文件打开失败");
        return;
    }
    fwrite(&numUsers, sizeof(int), 1, fp);
    fwrite(users, sizeof(User), numUsers, fp);
    fclose(fp);
    printf("用户数据已保存到文件\n");
}


// 将图书数据保存到文件
void saveBooksToFile()
{
    FILE *fp;
    fp = fopen("books.dat", "wb");
    if (fp == NULL)
    {
        perror("文件打开失败");
        return;
    }
    fwrite(&numBooks, sizeof(int), 1, fp);
    fwrite(books, sizeof(Book), numBooks, fp);
    fclose(fp);
    printf("图书数据已保存到文件\n");
}


// 注销账号
void deleteUser(User *current_user)
{
    int index = -1;
    for (int i = 0; i < numUsers; i++)
    {
        if (users[i].account == current_user->account)
        {
            index = i;
            break;
        }
    }
    if (index == -1)
    {
        printf("找不到要注销的账号对应的信息，注销失败。\n");
        return;
    }
    // 将后面的用户信息往前覆盖要注销的用户信息
    for (int i = index; i < numUsers - 1; i++)
    {
        users[i] = users[i + 1];
    }
    numUsers--;
    printf("账号注销成功！\n2秒后返回主菜单！\n");
    Sleep(2000);
    system("cls");
}


// 检查是否已存在admin账号，不存在则创建默认的admin管理员账号
void is_admin_exist()
{
    int is_admin_exist = 0;
    for (int i = 0; i < numUsers; i++)
    {
        if (strcmp(users[i].account, "admin") == 0)
        {
            is_admin_exist = 1;
            break;
        }
    }
    if (!is_admin_exist)
    {
        User default_admin;
        strcpy(default_admin.account, "admin");
        strcpy(default_admin.password, "admin");
        default_admin.is_admin = 1;
        users[numUsers++] = default_admin;
        // 将新创建的默认管理员账号信息保存到文件中，避免下次启动丢失
        saveUsersToFile();
    }

    int choice;
    User *current_user = NULL;
}


// 添加默认的十本书
void is_book_exist()
{
    if (numBooks == 0)
    {
        Book defaultBooks[10] =
        {
            {1, "C语言编程之美", "编程语言", "电子工业出版社", "John Doe", "2020-05-01", "第一借阅室，A排1层", 0, ""},
            {2, "数据结构与算法进阶", "计算机科学", "机械工业出版社", "Alice Smith", "2021-02-10", "第二借阅室，B排2层", 0, ""},
            {3, "Python基础教程", "编程语言", "人民邮电出版社", "张伟", "2019-08-15", "第一借阅室，C排3层", 0, ""},
            {4, "数据库系统设计与实现", "数据库", "机械工业出版社", "Alice Smith", "2022-03-20", "第二借阅室，D排4层", 0, ""},
            {5, "计算机组成原理精要", "计算机系统", "清华大学出版社", "Tom Wilson", "2020-11-05", "第一借阅室，E排5层", 0, ""},
            {6, "Java核心技术详解", "编程语言", "机械工业出版社", "陈悦", "2021-07-08", "第二借阅室，F排6层", 0, ""},
            {7, "软件工程案例分析", "软件工程", "人民邮电出版社", "Frank Miller", "2023-01-10", "第一借阅室，G排7层", 0, ""},
            {8, "操作系统原理与实践", "计算机系统", "电子工业出版社", "David Lee", "2022-06-15", "第二借阅室，H排8层", 0, ""},
            {9, "Web前端开发实战", "编程语言", "人民邮电出版社", "张伟", "2021-04-20", "第一借阅室，I排9层", 0, ""},
            {10, "人工智能算法导论", "计算机科学", "清华大学出版社", "李明", "2023-05-05", "第二借阅室，J排10层", 0, ""}
        };
        for (int i = 0; i < 10; i++)
        {
            books[numBooks++] = defaultBooks[i];
        }
        saveBooksToFile();
    }
}




//  已经到底了  //
