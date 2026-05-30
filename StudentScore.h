#include <windows.h>
#include <conio.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#define PIX char
#ifndef STUDENT_SCORE_H
#define MAXOP 9//最大操作数
#define MAXLEN 10//最大输入长度
#define MINLEN 5//最小输入长度
#define ZOOM_H 0.6//子图片高度缩放率,值越小子图片越小
#define ZOOM_W 1.0//子图片宽度缩放率,值越小子图片越小
#define STUDENT (1 << 0)//学生
#define TEACHER (1 << 1)//老师
#define REG (1 << 0)//注册
#define LOG (1 << 1)//登录
#define OP1 (1 << 0)//操作1 - 16
#define OP2 (1 << 1)
#define OP3 (1 << 2)
#define OP4 (1 << 3)
#define OP5 (1 << 4)
#define OP6 (1 << 5)
#define OP7 (1 << 6)
#define OP8 (1 << 7)
#define OP9 (1 << 8)
#define NAN 0x7fffffff//int型最大值，用来标记无效信息
#define NEXTNODE (1 << 0)//双向链表按next遍历
#define PRENODE (1 << 1)//双向链表按pre遍历
#define CURPAGE (1 << 0)//当前页
#define NEXTPAGE (1 << 1)//下一页
#define PREPAGE (1 << 2)//前一页
struct Point{//点
    int x;
    int y;
};
struct Range{//范围
    Point begin_p;
    Point end_p;
};
Point Point_offset(Point p,Point offset){//点偏移
    p.x += offset.x;
    p.y += offset.y;
    return p;
}
Range Range_offset(Range range,Point offset){//范围偏移
    Point begin_p = Point_offset(range.begin_p,offset);
    Point end_p = Point_offset(range.end_p,offset);
    return {begin_p,end_p};
}
bool In_range(Range range,Point p,Point offset_p){//检测点是否在范围内
    int begin_x = range.begin_p.x;
    int begin_y = range.begin_p.y;
    int end_x = range.end_p.x;
    int end_y = range.end_p.y;
    int x = p.x - offset_p.x;
    int y = p.y - offset_p.y;
    return x >= begin_x && x <= end_x
    && y >= begin_y && y <= end_y;
}
struct String{
    int size;
    char* begin;
};
String *NewString(int size,char ch){//分配string内存
    String *str = (String*)malloc(sizeof(String));
    str->begin = (char*)malloc(size * sizeof(char));
    str->size = size;
    for(int i=0;i<size;i++){
        *(str->begin + i) = ch;
    }
    return str;
}
void freeString(String **str){//释放string内存
    if(*str != nullptr){
        free((*str)->begin);
        free(*str);
        *str = nullptr;
    }
    return;
}
String *TransPcharToString(char *word){
    int len = strlen(word);
    String *str = NewString(len,' ');
    for(int i=0;i<str->size;i++){
        *(str->begin + i) = word[i];
    }
    return str;
}
String *TransIntToString(int number){
    String *str = (String*)malloc(sizeof(String));
    int sign = 0;//符号位,负数为1
    if(number < 0){
        sign = 1;
        number = -number;
    }
    if(number == 0){
        str->size = 1;
        str->begin = (char*)malloc(sizeof(char));
        *(str->begin) = '0';
    }else{
        char word[100];
        int size = 0;
        while(number){
            int x = number % 10;
            word[size++] = '0' + x;
            number /= 10;
        }
        str->size = size + sign;
        str->begin = (char*)malloc(str->size * sizeof(char));
        *(str->begin) = sign == 1 ? '-' : '+';//sign == 0时首位填什么都信，会被后面覆盖
        for(int i=0;i<size;i++){
            *(str->begin + i + sign) = word[size - 1 - i];//反一下
        }
    }
    return str;
}
String *TransPcharToFixedString(char *p,int size){//将char字符串转化为定长string
    String *str = NewString(size,' ');
    int len = strlen(p);
    for(int i=0;i<len;i++){
        *(str->begin + i) = *(p + i);
    }
    return str;
}
String *TransIntToFixedString(int number,int size){//将int转换为定长string
    String *num = TransIntToString(number);
    String *str = NewString(size,' ');
    for(int i=0;i<num->size;i++){
        *(str->begin + i) = *(num->begin + i);
    }
    return str;
}
/********************************************** */
struct IMAGE{//一维数组模拟二维
    int height;
    int width;
    PIX* leftUp;
};
IMAGE *NewIMAGE(int height,int width){//分配图片内存
    IMAGE *img = (IMAGE*)malloc(sizeof(IMAGE));
    img->height = height;
    img->width = width;
    int size = height * width;
    img->leftUp = (PIX*)malloc(size * sizeof(PIX));
    for(int i=0;i<size;i++){//初始化空格
        *(img->leftUp + i) = ' ';
    }
    return img;
}
void freeIMAGE(IMAGE **img){//释放图片内存
    if(*img != nullptr){
        free((*img)->leftUp);
        free(*img);
        *img = nullptr;
    }
    return;
}

void HideCursor(){//隐藏光标
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursor;
    GetConsoleCursorInfo(handle,&cursor);
    cursor.bVisible = false;
    SetConsoleCursorInfo(handle,&cursor);
    return;
}
void ShowCursor(){//显示光标
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursor;
    GetConsoleCursorInfo(handle,&cursor);
    cursor.bVisible = true;
    SetConsoleCursorInfo(handle,&cursor);
    return;
}
void Goto(Point p){
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD pos = {(short)p.x,(short)p.y};
    SetConsoleCursorPosition(handle,pos);
    return;
}
void CloseKeyboardInput(){//关闭键盘输入
    HANDLE handle = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    GetConsoleMode(handle,&mode);
    mode &= ~ENABLE_LINE_INPUT;
    mode &= ~ENABLE_ECHO_INPUT;
    mode &= ~ENABLE_PROCESSED_INPUT;
    SetConsoleMode(handle,mode);
    return;
}
void OpenKeyboardInput(){//开启键盘输入
    HANDLE handle = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    GetConsoleMode(handle,&mode);
    mode |= ENABLE_LINE_INPUT;
    mode |= ENABLE_ECHO_INPUT;
    mode |= ENABLE_PROCESSED_INPUT;
    SetConsoleMode(handle,mode);
    return;
}
void OpenMouseInput(){//开启鼠标输入
    HANDLE handle = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    GetConsoleMode(handle,&mode);
    mode |= ENABLE_MOUSE_INPUT;
    mode |= ENABLE_EXTENDED_FLAGS;
    mode &= ~ENABLE_QUICK_EDIT_MODE;
    SetConsoleMode(handle,mode);
}
void CloseMouseInput(){//关闭鼠标输入
    HANDLE handle = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode;
    GetConsoleMode(handle,&mode);
    mode &= ~ENABLE_MOUSE_INPUT;
    mode &= ~ENABLE_EXTENDED_FLAGS;
    mode |= ENABLE_QUICK_EDIT_MODE;
    SetConsoleMode(handle,mode);
}
void WriteChar(int x,int y,char ch){
    HANDLE handle = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD isWrite;
    COORD pos = {(short)x,(short)y};
    WriteConsoleOutputCharacterA(handle,&ch,1,pos,&isWrite);
    return;
}

bool IsMouseClicked(Point* click_pos){//鼠标左键检测
    HANDLE handle = GetStdHandle(STD_INPUT_HANDLE);
    INPUT_RECORD record;
    DWORD read;
    DWORD event;
    GetNumberOfConsoleInputEvents(handle,&event);
    if(event == 0){//无事件
        return false;
    }
    bool res = false;
    while(event--){   
        ReadConsoleInput(handle,&record,1,&read);
        if(record.EventType == MOUSE_EVENT){//是鼠标事件
            MOUSE_EVENT_RECORD mouse = record.Event.MouseEvent;
            if(mouse.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED){//左键被点击
                int x = mouse.dwMousePosition.X;
                int y = mouse.dwMousePosition.Y;
                *click_pos = {x,y};
                res |= true;
            }
        }else{//非鼠标事件重新写入缓冲区
            WriteConsoleInput(handle,&record,1,&read);
        }
    }
    return res;
}

void ClearKeysInput(){
    while(_kbhit()){
        _getch();
    }
    return;
}
bool CopyIMAGE(IMAGE* img_from,IMAGE* img_to){//图像拷贝
    int from_height = img_from->height;
    int from_width = img_from->width;
    int to_height = img_to->height;
    int to_width = img_to->width;
    if(from_height != to_height || from_width != to_width){//尺寸不同
        return false;
    }
    int size = from_height * from_width;
    for(int i=0;i<size;i++){
        *(img_to->leftUp + i) = *(img_from->leftUp + i);
    }
    return true;
}

void ShowIMAGE(Point start_pos,IMAGE* img){//显示图片
    int height = img->height;
    int width = img->width;
    for(int add_y = 0;add_y < height;add_y++){
        for(int add_x = 0;add_x < width;add_x++){
            int index = add_y * width + add_x;
            int nx = start_pos.x + add_x;
            int ny = start_pos.y + add_y;
            PIX ch = *(img->leftUp + index);
            WriteChar(nx,ny,ch);
        }
    }
    return;
}

void InsertPIX(IMAGE* img,PIX pix,int x,int y){//插入像素
    int index = y * img->width + x;
    *(img->leftUp + index) = pix;
    return; 
}

void FillIMAGE(IMAGE* img,Point begin_p,Point end_p,char ch){
    if(begin_p.x <= end_p.x && begin_p.y <= end_p.y){
        for(int y = begin_p.y;y <= end_p.y;y++){
            for(int x = begin_p.x;x <= end_p.x;x++){
                InsertPIX(img,ch,x,y);
            }
        }
    }
    return;
}
void InsertIMAGE(IMAGE* img_from,IMAGE* img_to,int begin_x,int begin_y){//插入图片
    int from_height = img_from->height;
    int from_width = img_from->width;
    for(int add_y = 0;add_y < from_height;add_y++){
        for(int add_x = 0;add_x < from_width;add_x++){
            int nx = add_x + begin_x;
            int ny = add_y + begin_y;
            int index = add_y * from_width + add_x;
            PIX pix = *(img_from->leftUp + index);
            if(pix != ' '){
                InsertPIX(img_to,pix,nx,ny);
            }

        }
    }
    return;
}

void Insert_String_to_IMAGE(String* str,IMAGE* img,Point begin_p){
    int size = str->size;
    int begin_x = begin_p.x;
    int begin_y = begin_p.y;
    int width = img->width;
    int index;
    for(int i=0;i<size;i++){
        index = begin_y * width + begin_x + i;
        *(img->leftUp + index) = *(str->begin + i);
    }
    return;
}

void ClearIMAGE(IMAGE* img){
    int size = img->width * img->height;
    for(int i=0;i<size;i++){
        *(img->leftUp + i) = ' ';
    }
    return;
}

struct InfomationBox{
    int height;
    int width;
    IMAGE* image;
    Point left_up;
    Range Enter_r;
};
void ShowInfomation(InfomationBox* info){
    ShowIMAGE(info->left_up,info->image);
    Point click_p;
    bool click_enter = false;
    while(true){
        if(IsMouseClicked(&click_p)){
            click_enter = In_range(info->Enter_r,click_p,info->left_up);
        }
        if(click_enter){//点击确认
            break;
        }
    }
    return;
}
struct AboutBox{//关于框
    int height;
    int width;
    Point left_up;
    Range about_r;
    Range back_r;
    IMAGE *image;
};
AboutBox *NewAbout(int height,int width,Point left_up,Range about_r,Range back_r){
    AboutBox *about = (AboutBox*)malloc(sizeof(AboutBox));
    about->height = height;
    about->width = width;
    about->left_up = left_up;
    about->about_r = about_r;
    about->back_r = back_r;
    about->image = NewIMAGE(height,width);
    return about;
}
void AboutSystem(AboutBox *about){//关于系统
    ShowIMAGE(about->left_up,about->image);
    Point click_p;
    while(true){
        if(IsMouseClicked(&click_p)){
            if(In_range(about->back_r,click_p,about->left_up)){
                break;
            }
        }
    }
    return;
}
struct IdentityBox{//身份框
    int height;
    int width;
    Point left_up;
    Range student_r;
    Range teacher_r;
    IMAGE *image;
    AboutBox *about;
};
IdentityBox *NewIdentityBox(int height,int width,Point left_up,Range s_r,Range t_r,AboutBox *about){
    IdentityBox *id = (IdentityBox*)malloc(sizeof(IdentityBox));
    id->height = height;
    id->width = width;
    id->left_up = left_up;
    id->student_r = s_r;
    id->teacher_r = t_r;
    id->about = about;
    id->image = NewIMAGE(height,width);
    return id;
}
int IdentityChooseSystem(IdentityBox* id){//身份选择系统
    ShowIMAGE(id->left_up,id->image);
    Point click_p;
    bool click_student = false;
    bool click_teacher = false;
    bool click_about = false;
    while(true){
        if(IsMouseClicked(&click_p)){//更新
            click_student = In_range(id->student_r,click_p,id->left_up);
            click_teacher = In_range(id->teacher_r,click_p,id->left_up);
            click_about = In_range(id->about->about_r,click_p,id->left_up);
        }
        if(click_teacher){//选老师
            return TEACHER;
        }
        if(click_student){//选学生
            return STUDENT;
        }
        if(click_about){
            AboutSystem(id->about);
            ShowIMAGE(id->left_up,id->image);
            click_about = false;
        }
    }
}
struct LineData{//行数据
    int size;
    int max_size;
    int *begin;
};
LineData *NewLineData(int max_size){//分配内存
    LineData *lineData = (LineData*)malloc(sizeof(LineData));
    lineData->size = 0;
    lineData->max_size = max_size;
    lineData->begin = (int*)malloc(sizeof(int) * max_size);
    return lineData;
}
void freeLineData(LineData **lineData){//释放内存
    if(*lineData != nullptr){
        free((*lineData)->begin);
        free(*lineData);
        *lineData = nullptr;
    }
    return;
}
char *ReadLineDataByPchar(LineData* line){//以字符数组读取
    int size = line->size;
    char *str = (char*)malloc(sizeof(char) * (size + 1));
    for(int i=0;i<size;i++){
        *(str + i) = (char)*(line->begin + i);//把int转为char
    }
    *(str + size) = '\0';
    return str;
}
int ReadLineDataByInt(LineData* line){//以int读取
    int sign = 1;//符号...虽然说怎么可能出现分数为负...
    int num = 0;//数字部分
    int size = line->size;
    int pos = 0;//line的数字部分起始下标
    if(size == 0){
        return NAN;//返回INF表示无效数据
    }
    if(*(line->begin + pos) == '+'){//首位为+
        pos++;
    }else if(*(line->begin + pos) == '-'){//首位为-
        sign = -1;
        pos++;
    }
    for(int i=pos;i<size;i++){//检查非法字符
        int ch = *(line->begin + i);
        if(ch < '0' || ch > '9'){//出现非数字字符
            return NAN;//返回INF表示无效数据
        }
    }
    for(int i=pos;i<size;i++){//计算数字部分
        num = num * 10 + *(line->begin + i) - '0';        
    }
    return sign * num;//返回具体值
}
int CodeLineData(LineData* data){//加密数据,就是简单求和.....
    int size = data->size;
    int sum = 0;
    for(int i=0;i<size;i++){
        sum += *(data->begin + i);
    }
    return sum;
}

void InputLineData(LineData *input,Range range,int max_size,bool visible){//数据输入
    ClearKeysInput();
    int x = range.begin_p.x + input->size;
    int y = range.begin_p.y;
    Goto({x,y});
    OpenKeyboardInput();
    ShowCursor();
    Point click_p;
    while(true){
        if(IsMouseClicked(&click_p) && In_range(range,click_p,{0,0}) == false){//鼠标点击输入框外
            break;
        }
        if(_kbhit()){//缓冲区有按键事件
            int ch = _getch();
            if(ch == '\r'){//回车符
                break;
            }else if(ch == '\b'){//退格符
                x = input->size == 0 ? x : x - 1;
                input->size = input->size == 0 ? 0 : input->size - 1;
                Goto({x,y});
                WriteChar(x,y,' ');//当前位置留空
            }else if(input->size < max_size){//还能输入
                WriteChar(x,y,visible ? (char)ch : '*');//visible = true表示可见，反之不可见
                *(input->begin + input->size++) = ch;
                x++;
                Goto({x,y});
            }
            ClearKeysInput();
        }
    }
    CloseKeyboardInput();
    HideCursor();
    return;
}
struct AccountData{//账户数据
    int account;
    int password;
};
bool ReadAccountData(char *path,AccountData *data){//读取信息
    FILE *file = fopen(path,"r");
    if(file != nullptr){//打开成功
        bool res = fscanf(file,"%d %d",&data->account,&data->password);
        fclose(file);
        return res;//读取成功或否
    }
    return false;//打开失败
}
bool WriteAccountData(char *path,AccountData data){//写入信息
    FILE *file = fopen(path,"w");
    if(file != nullptr){//创建成功
        bool res = fprintf(file,"%d %d",data.account,data.password);
        fclose(file);
        return res;//写入成功与否
    }
    return false;//创建失败
}

struct RegisterBox{//注册框
    IMAGE* register_img;
    InfomationBox *infoBox;//注册失败提示
    int height;
    int width;
    int max_input_size;//最大输入
    int min_input_size;//最小输入
    char *writePath;//注册数据写入路径
    Range account_input_r;//账号输入范围
    Range password_input_r;//密码输入范围
    Range enter_r;//确认按键范围
    Range cancel_r;//取消按键范围
    Point left_up;//左上角
};
bool RegisterSystem(RegisterBox* reg){//注册系统
    ShowIMAGE(reg->left_up,reg->register_img);
    LineData *account = NewLineData(reg->max_input_size);
    LineData *password = NewLineData(reg->max_input_size);
    Point click_p;
    bool click_account = false;
    bool click_password = false;
    bool click_enter = false;
    bool click_cancel = false;
    bool res;//注册结果
    while(true){
        if(IsMouseClicked(&click_p)){
            click_account = In_range(reg->account_input_r,click_p,reg->left_up);
            click_password = In_range(reg->password_input_r,click_p,reg->left_up);
            click_enter = In_range(reg->enter_r,click_p,reg->left_up);
            click_cancel = In_range(reg->cancel_r,click_p,reg->left_up);
        }
        if(click_account){//输入账号
            Range input_r = Range_offset(reg->account_input_r,reg->left_up);
            InputLineData(account,input_r,reg->max_input_size,false);
            click_account = false;
        }
        if(click_password){//输入密码
            Range input_r = Range_offset(reg->password_input_r,reg->left_up);
            InputLineData(password,input_r,reg->max_input_size,false);
            click_password = false;
        }
        if(click_enter){//确认注册
            if(account->size >= reg->min_input_size
            && password->size >= reg->min_input_size){//长度合法
                AccountData data;
                data.account = CodeLineData(account);
                data.password = CodeLineData(password);
                WriteAccountData(reg->writePath,data);
                res = true;//注册成功
                break;
            }else{//长度不合法
                account->size = 0;//清空旧账号密码
                password->size = 0;
                ShowInfomation(reg->infoBox);//提示信息
                ShowIMAGE(reg->left_up,reg->register_img);//填补覆盖区域
            }
            click_enter = false;
        }
        if(click_cancel){//取消注册
            click_cancel = false;
            res = false;//注册失败,退出注册系统
            break;
        }
    }
    freeLineData(&account);//释放内存
    freeLineData(&password);
    return res;
}

struct LoginBox{//登录框
    IMAGE* login_img;
    InfomationBox *infoBox;//登录失败提示
    int height;
    int width;
    int max_input_size;
    char *readPath;//读取账户信息路径
    Range account_input_r;
    Range password_input_r;
    Range enter_r;
    Range cancel_r;
    Point left_up;
};
bool LoginSystem(LoginBox *login){//登录系统
    ShowIMAGE(login->left_up,login->login_img);
    LineData *account = NewLineData(login->max_input_size);
    LineData *password = NewLineData(login->max_input_size);
    Point click_p;
    bool click_account = false;
    bool click_password = false;
    bool click_enter = false;
    bool click_cancel = false;
    bool res;//登录结果
    while(true){
        if(IsMouseClicked(&click_p)){
            click_account = In_range(login->account_input_r,click_p,login->left_up);
            click_password = In_range(login->password_input_r,click_p,login->left_up);
            click_enter = In_range(login->enter_r,click_p,login->left_up);
            click_cancel = In_range(login->cancel_r,click_p,login->left_up);
        }
        if(click_account){//输入账户
            Range input_r = Range_offset(login->account_input_r,login->left_up);
            InputLineData(account,input_r,login->max_input_size,false);
            click_account = false;
        }
        if(click_password){//输入密码
            Range input_r = Range_offset(login->password_input_r,login->left_up);
            InputLineData(password,input_r,login->max_input_size,false);
            click_password = false;
        }
        if(click_enter){//确认登录
            int acc = CodeLineData(account);//输入的账号
            int pass = CodeLineData(password);//输入的密码
            AccountData data;
            if(ReadAccountData(login->readPath,&data)){//获取账号成功
                if(data.account == acc && data.password == pass){//账号密码正确
                    res = true;//登录成功
                    break;
                }else{//错误
                    account->size = 0;//清空账号密码
                    password->size = 0;
                    ShowInfomation(login->infoBox);//登录失败提示
                    ShowIMAGE(login->left_up,login->login_img);
                }
            }
            click_enter = false;
        }
        if(click_cancel){//取消登录
            res = false;//退出登录，登录失败
            click_cancel = false;
            break;
            
        }
    }
    freeLineData(&account);//释放内存
    freeLineData(&password);
    return res;
}

int RegOrLogin(char TeacherPath[],char StudentPath[],int id){//如果没注册过则注册，反之登录
    int res = REG;
    if(id == TEACHER){//老师身份
        FILE *file = fopen(TeacherPath,"r");
        if(file != nullptr){//有信息文件，注册过
            res = LOG;
        }
    }else{
        FILE *file = fopen(StudentPath,"r");
        if(file != nullptr){
            res = LOG;
        }
    }
    return res;
}
struct StudentData{//学生数据
    char *name;
    char *id;
    int *score;
    int score_size;
    int score_sum;//总分
};
void freeStudentData(StudentData **data){//释放内存,之所以没有分配，是因为应用情况比较复杂，不好统一
    if(*data != nullptr){
        free((*data)->id);
        free((*data)->name);
        free((*data)->score);
        free(*data);
        *data = nullptr;
    }
    return;
}
StudentData *CopyStudentData(StudentData *data){//拷贝学生数据
    if(data == nullptr){
        return nullptr;
    }else{
        StudentData *res = (StudentData*)malloc(sizeof(StudentData));
        int id_len = strlen(data->id);
        int name_len = strlen(data->name);
        res->score_size = data->score_size;
        res->score = (int*)malloc(sizeof(int) * res->score_size);
        res->id = (char*)malloc(sizeof(char) * (id_len + 1));
        res->name = (char*)malloc(sizeof(char) * (name_len + 1));
        for(int i=0;i <= id_len;i++){
            *(res->id + i) = *(data->id + i);
        }
        for(int i=0;i <= name_len;i++){
            *(res->name + i) = *(data->name + i);
        }
        for(int i=0;i < data->score_size;i++){
            *(res->score + i) = *(data->score + i);
        }
        res->score_sum = data->score_sum;
        return res;
    }
}
struct Node{
    StudentData *data;
    Node* pre;
    Node* next;
};//链表节点
struct List{//链表
    Node *head;
    Node *tail;
    int size;
};
Node *NewNode(StudentData *data){//分配节点内存
    Node *node = (Node*)malloc(sizeof(Node));
    node->next = node->pre = nullptr;
    node->data = data;
    return node;
}
List *NewList(){//分配链表内存
    List *list = (List*)malloc(sizeof(List));
    list->head = list->tail = nullptr;
    list->size = 0;
    return list;
}
void freeNode(Node **node){//释放节点内存
    if(*node != nullptr){
        freeStudentData(&((*node)->data));
        free(*node);
        *node = nullptr;
    }
    return;
}
bool InsertNode(List *list,Node *node){//尾插
    if(node == nullptr){
        return false;
    }else if(list->tail == nullptr){
        list->head = list->tail = node;
    }else{
        node->pre = list->tail;
        list->tail->next = node;
        list->tail = node;
    }
    list->size++;//个数加1
    return true;
}
bool DeleteNode(List *list,char *name,char *id){//选择性删除
    if(list->head == nullptr){//空节点
        return false;
    }else{
        if(strcmp(list->head->data->name,name) == 0 && strcmp(list->head->data->id,id) == 0){//头删
            if(list->head == list->tail){//就剩一个节点
                freeNode(&(list->head));
                list->tail = nullptr;
            }else{
                list->head = list->head->next;
                freeNode(&(list->head->pre));
            }
            list->size--;
        }else if(strcmp(list->tail->data->name,name) == 0 && strcmp(list->tail->data->id,id) == 0){//尾删
            if(list->head == list->tail){//就剩一个节点
                freeNode(&(list->head));
                list->tail = nullptr;
            }else{
                list->tail = list->tail->pre;
                freeNode(&(list->tail->next));
            }
            list->size--;
        }else{//一般情况
            Node *cur = list->head;
            while(cur != nullptr){
                if(strcmp(cur->data->name,name) == 0 && strcmp(cur->data->id,id) == 0){//删除cur
                    cur->pre->next = cur->next;
                    cur->next->pre = cur->pre;
                    freeNode(&cur);
                    list->size--;
                    /*按理说id不该重复,找到就该退出,但出于防呆设计,继续查找*/
                }
            }
        }
    }
    return true;
}
void DeleteList(List *list){//删除整个链表
    Node *cur = list->head;
    while(cur != nullptr){
        Node *next = cur->next;
        freeNode(&cur);
        cur = next;
    }
    list->head = list->tail = nullptr;//头尾置空
    list->size = 0;
}
void freeList(List **list){//彻底释放链表内存，不再复用
    if(*list != nullptr){
        DeleteList(*list);
        free(*list);
        *list = nullptr;
    }
    return;
}
Node *CopyNode(Node *node){//深拷贝节点
    if(node == nullptr){
        return nullptr;
    }else{
        Node *cur = NewNode(CopyStudentData(node->data));
        return cur;
    }
}
List *CopyList(List *list){//深拷贝链表
    List *res = NewList();
    for(Node *cur = list->head;cur != nullptr;cur = cur->next){
        InsertNode(res,CopyNode(cur));
    }
    return res;
}
void SortByTotalScore(List *list){//链表按总分升序排序
    for(Node *i = list->head;i != nullptr;i = i->next){
        for(Node *j = list->tail;j != i;j = j->pre){
            if(j->pre->data->score_sum > j->data->score_sum){
                StudentData *tmp = j->data;
                j->data = j->pre->data;
                j->pre->data = tmp;
            }
        }
    }
    return;
}
void SortById(List *list){//按id字典序升序排
    for(Node *i = list->head;i != nullptr;i = i->next){
        for(Node *j = list->tail;j != i;j = j->pre){
            if(strcmp(j->pre->data->id,j->data->id) > 0){//前者id字典序大
                StudentData *tmp = j->data;
                j->data = j->pre->data;
                j->pre->data = tmp;
            }
        }
    }
}
void SortByName(List *list){//按name字典序升序排
    for(Node *i = list->head;i != nullptr;i = i->next){
        for(Node *j = list->tail;j != i;j = j->pre){
            if(strcmp(j->pre->data->name,j->data->name) > 0){//前者name字典序大
                StudentData *tmp = j->data;
                j->data = j->pre->data;
                j->pre->data = tmp;
            }
        }
    }
}
void UseNodeFillIMAGE(IMAGE *img,Node *cur,int size,int dir){//把node里的数据填充到图片里
    ClearIMAGE(img);//先清空图片
    int cnt = 0;
    char c_nan[] = "NaN";//无效数字提示
    Point write_p = {0,0};
    String *str = nullptr;
    String *str_nan = TransPcharToFixedString(c_nan,MAXLEN);
    while(cnt < size && cur != nullptr){//数量不超且节点不空
        freeString(&str);//释放旧数据内存
        str = TransPcharToFixedString(cur->data->name,MAXLEN);//读入name
        Insert_String_to_IMAGE(str,img,write_p);
        write_p.x += str->size + 1;//换到下个位置，+1是为了数据间留空
        freeString(&str);
        str = TransPcharToFixedString(cur->data->id,MAXLEN);
        Insert_String_to_IMAGE(str,img,write_p);
        write_p.x += str->size + 1;
        for(int i=0;i<cur->data->score_size;i++){
            if(*(cur->data->score + i) != NAN){//有效数字
                freeString(&str);
                str = TransIntToFixedString(*(cur->data->score + i),MAXLEN);
                Insert_String_to_IMAGE(str,img,write_p);
                write_p.x += str->size + 1;              
            }else{//无效数字
                Insert_String_to_IMAGE(str_nan,img,write_p);
                write_p.x += str_nan->size + 1;
            }
        }
        freeString(&str);
        str = TransIntToFixedString(cur->data->score_sum,MAXLEN);
        Insert_String_to_IMAGE(str,img,write_p);//总分显示
        write_p.x = 0;
        write_p.y++;//下一行
        cnt++;
        cur = dir == NEXTNODE ? cur->next : cur->pre;
    }
    freeString(&str);
    freeString(&str_nan);
    return;
}
struct OperatorBox{//操作框
    int op_type;//操作类型
    int height;
    int width;
    int data_size;//数据个数,name id score1....n
    Range op_r;//菜单界面操作点击范围
    IMAGE *image;//操作页面图片
    Point left_up;//图片左上角位置
    Point son_img_left_up;//子图片的位置
    Range *data_r;//所有数据输入检测范围
    Range special_r;//特殊功能按键范围，不同场景下作用不同
    Range back_r;//返回键范围
    Range next_page_r;//下一页和前一页按键的点击范围
    Range pre_page_r;//...其实最好是独立出一个结构体,但考虑单独写会导致阻塞,算了
};
void InitOperatorBox
(OperatorBox *opBox,int height,int width,int d_size,int type,Range op_r,Range special_r,
    Range back_r,Range next_r,Range pre_r,Range *data_r,Point left_up,Point son_left_up)
{//初始化函数
    opBox->op_type = type;
    opBox->height = height;
    opBox->width = width;
    opBox->op_r = op_r;
    opBox->left_up = left_up;
    opBox->data_size = d_size;
    opBox->data_r = data_r;
    opBox->special_r = special_r;
    opBox->back_r = back_r;
    opBox->son_img_left_up = son_left_up;
    opBox->next_page_r = next_r;
    opBox->pre_page_r = pre_r;
    opBox->image = NewIMAGE(height,width);
    return;
}
struct PageBox{//页面框
    int cur_page;//当前页码
    int max_page;//最大页码
    int show_size;//每页显示数据条数
    int page_height;//页高
    int page_width;//页宽
    IMAGE *image;//当前页图片
    Node **begin_node;//记录每页的开始节点
};
PageBox *NewPageBox(List *list,int size,int height,int width,int dir){//分配PageBox内存
    PageBox *page = (PageBox*)malloc(sizeof(PageBox));
    page->cur_page = 0;
    page->show_size = size;
    page->page_height = height;
    page->page_width = width;
    page->image = NewIMAGE(height,width);
    page->max_page = (list->size + size - 1) / size;//向上取整
    page->begin_node = (Node**)malloc(sizeof(Node*) * page->max_page);
    Node *node = dir == NEXTNODE ? list->head : list->tail;
    for(int i=0;i<list->size;i++,node = dir == NEXTNODE ? node->next : node->pre){
        if(i % size == 0){//找到该页头节点
            *(page->begin_node + i / size) = node;
        }
    }
    return page;
}
void ShowPage(Point left_up,PageBox *page,int pageType,int dir){//显示页
    if(page->max_page == 0){//没数据，直接返回
        return;
    }
    if(pageType == PREPAGE){//前一页
        page->cur_page = page->cur_page - 1 >= 0 ? page->cur_page - 1 : page->cur_page;
    }else if(pageType == NEXTPAGE){//下一页
        page->cur_page = page->cur_page + 1 < page->max_page ? page->cur_page + 1 : page->cur_page;
    }
    UseNodeFillIMAGE(page->image,*(page->begin_node + page->cur_page),page->show_size,dir);
    ShowIMAGE(left_up,page->image);
    return;
}

void freePageBox(PageBox **page){//释放pageBox内存
    if(*page != nullptr){
        free((*page)->begin_node);
        freeIMAGE(&((*page)->image));
        free(*page);
        *page = nullptr;
    }
    return;
}
bool StdLineRead(Node **node,FILE *file,int data_size){//标准行读取
    bool res = true;
    StudentData *data = (StudentData*)malloc(sizeof(StudentData));
    data->name = (char*)malloc(sizeof(char) * (MAXLEN + 1));//+1留给'\0‘
    data->id = (char*)malloc(sizeof(char) * (MAXLEN + 1));
    data->score_size = data_size - 2;
    data->score = (int*)malloc(sizeof(int) * data->score_size);
    res &= fscanf(file,"%s",data->name) == 1 ? true : false;//读取name
    res &= fscanf(file,"%s",data->id) == 1 ? true : false;//读取id
    for(int i=0;i<data->score_size;i++){//读取分数
        res &= fscanf(file,"%d",data->score + i) == 1 ? true : false;
    }
    res &= fscanf(file,"%d",&(data->score_sum)) == 1 ? true : false;
    if(res){
        *node = NewNode(data);
    }else{
        freeStudentData(&data);
    }
    return res;
}
void StdDataRead(List *list,char *path,int data_size){//标准数据读取
    FILE *file = fopen(path,"r");
    if(file != nullptr){
        Node *node;
        while(StdLineRead(&node,file,data_size)){//未到文件末尾
            InsertNode(list,node);
        }
        fclose(file);
    }
    return;
}
void StdDataWrite(List *list,char *path){//标准数据写入
    FILE *file = fopen(path,"w");//这里采用w打开。覆盖旧数据，并非append,便于删除,更改操作
    if(file != nullptr){
        Node *node = list->head;
        while(node != nullptr){
            fprintf(file,"%s %s",node->data->name,node->data->id);//写入name和id
            for(int i=0;i<node->data->score_size;i++){//写入score1...n
                fprintf(file," %d",*(node->data->score + i));
            }
            fprintf(file," %d\n",node->data->score_sum);//写入总分,行尾换行
            node = node->next;
        }
        fclose(file);
    }
    return;
}
Node *StdDataInput(OperatorBox *opBox){//标准数据输入
    int max_size = MAXLEN;//最大输入数
    LineData **line = (LineData**)malloc(sizeof(LineData*) * opBox->data_size);
    for(int i=0;i<opBox->data_size;i++){
        *(line + i) = NewLineData(max_size);
    }
    Point click_p;
    while(true){
        if(IsMouseClicked(&click_p)){
            if(In_range(opBox->special_r,click_p,opBox->left_up)){//此次输入完毕
                break;
            }
            for(int i=0;i<opBox->data_size;i++){//输入框判断
                if(In_range(*(opBox->data_r + i),click_p,opBox->left_up)){
                    Range input_r = Range_offset(*(opBox->data_r + i),opBox->left_up);
                    InputLineData(*(line + i),input_r,max_size,true);
                }
            }
        }
    }
    /*
    这个数据每一行的格式是这样
    name id score1 score2 ... scoreN score_sum
    数据之间以一个空格分隔，行尾换行 
    */
    StudentData *data = (StudentData*)malloc(sizeof(StudentData));
    data->name = ReadLineDataByPchar(*(line + 0));
    data->id = ReadLineDataByPchar(*(line + 1));
    data->score_size = opBox->data_size - 2;//name和id占2个
    data->score = (int*)malloc(sizeof(int) * data->score_size);
    data->score_sum = 0;
    for(int i=2;i<opBox->data_size;i++){
        *(data->score + i - 2) = ReadLineDataByInt(*(line + i));
        data->score_sum += *(data->score + i - 2) != NAN ? *(data->score + i - 2) : 0;
    }
    for(int i=0;i<opBox->data_size;i++){
        freeLineData(line + i);
    }
    free(line);
    ShowIMAGE(opBox->left_up,opBox->image);//覆盖掉输入的信息
    Node *node = NewNode(data);
    return node;
}
void Op1System(OperatorBox *opBox,List *list){//按总分排序(含升序，降序)
    ShowIMAGE(opBox->left_up,opBox->image);
    int height = (int)(opBox->height * ZOOM_H);
    int width = (int)(opBox->width * ZOOM_W);
    int size = height;
    bool descending = true;//是否降序
    List *list_res = CopyList(list);//排序后链表头
    SortByTotalScore(list_res);//按总分升序排
    PageBox *ascendingPage =  NewPageBox(list_res,size,height,width,NEXTNODE);//升序页
    PageBox *descendingPage = NewPageBox(list_res,size,height,width,PRENODE);//降序页
    ShowPage(opBox->son_img_left_up,descendingPage,CURPAGE,PRENODE);//默认降序
    Point click_p;
    Range special_r = Range_offset(opBox->special_r,opBox->left_up);
    int x = special_r.begin_p.x;
    int y = special_r.begin_p.y;
    while(true){
        if(IsMouseClicked(&click_p)){
            if(In_range(opBox->special_r,click_p,opBox->left_up)){//切换排序
                descending = !descending;
                if(descending){//变为降序
                    WriteChar(x,y,'v');
                    descendingPage->cur_page = 0;//回到首页
                    ShowPage(opBox->son_img_left_up,descendingPage,CURPAGE,PRENODE);
                }else{//变为升序
                    WriteChar(x,y,'^');
                    ascendingPage->cur_page = 0;
                    ShowPage(opBox->son_img_left_up,ascendingPage,CURPAGE,NEXTNODE);
                }
            }
            if(In_range(opBox->pre_page_r,click_p,opBox->left_up)){//上一页
                if(descending){
                    ShowPage(opBox->son_img_left_up,descendingPage,PREPAGE,PRENODE);
                }else{
                    ShowPage(opBox->son_img_left_up,ascendingPage,PREPAGE,NEXTNODE);
                }
            }
            if(In_range(opBox->next_page_r,click_p,opBox->left_up)){//下一页
                if(descending){
                    ShowPage(opBox->son_img_left_up,descendingPage,NEXTPAGE,PRENODE);
                }else{
                    ShowPage(opBox->son_img_left_up,ascendingPage,NEXTPAGE,NEXTNODE);
                }    
            }
            if(In_range(opBox->back_r,click_p,opBox->left_up)){
                break;
            }
        }
    }
    freePageBox(&descendingPage);
    freePageBox(&ascendingPage);
    freeList(&list_res);
    return;
}

void Op2System(OperatorBox *opBox,List *list){//打印学生记录
    ShowIMAGE(opBox->left_up,opBox->image);
    int height = (int)(opBox->height * ZOOM_H);
    int width = (int)(opBox->width * ZOOM_W);
    int size = height;
    PageBox *page = NewPageBox(list,size,height,width,NEXTNODE);
    Point click_p;
    ShowPage(opBox->son_img_left_up,page,CURPAGE,NEXTNODE);
    while(true){
        if(IsMouseClicked(&click_p)){//鼠标点击
            if(In_range(opBox->pre_page_r,click_p,opBox->left_up)){//上一页
                ShowPage(opBox->son_img_left_up,page,PREPAGE,NEXTNODE);
            }
            if(In_range(opBox->next_page_r,click_p,opBox->left_up)){//下一页
                ShowPage(opBox->son_img_left_up,page,NEXTPAGE,NEXTNODE);
            }
            if(In_range(opBox->back_r,click_p,opBox->left_up)){//返回
                break;
            }
        }
    }
    freePageBox(&page);
    return;
}
void Op3System(OperatorBox *opBox,List *list){//按姓名字典序升序排序
    ShowIMAGE(opBox->left_up,opBox->image);
    int height = (int)(opBox->height * ZOOM_H);
    int width = (int)(opBox->width * ZOOM_W);
    int size = height;
    List *list_res = CopyList(list);
    SortByName(list_res);
    PageBox *page = NewPageBox(list_res,size,height,width,NEXTNODE);
    ShowPage(opBox->son_img_left_up,page,CURPAGE,NEXTNODE);
    Point click_p;
    while(true){
        if(IsMouseClicked(&click_p)){
            if(In_range(opBox->pre_page_r,click_p,opBox->left_up)){//上一页
                ShowPage(opBox->son_img_left_up,page,PREPAGE,NEXTNODE);
            }
            if(In_range(opBox->next_page_r,click_p,opBox->left_up)){//下一页
                ShowPage(opBox->son_img_left_up,page,NEXTPAGE,NEXTNODE);  
            }
            if(In_range(opBox->back_r,click_p,opBox->left_up)){
                break;
            }
        }
    }
    freePageBox(&page);
    freeList(&list_res);
    return;
}
void Op4System(OperatorBox *opBox,List *list){//查找记录
    ShowIMAGE(opBox->left_up,opBox->image);
    PageBox *page = nullptr;
    Point click_p;
    List *list_res = NewList();//查找结果链表
    int height = (int)(opBox->height * ZOOM_H);
    int width = (int)(opBox->width * ZOOM_W);
    int show_size = height;//显示数据数
    while(true){
        if(IsMouseClicked(&click_p)){//有鼠标点击
            if(In_range(opBox->special_r,click_p,opBox->left_up)){//第一次点击,开始输入数据
                ShowIMAGE(opBox->left_up,opBox->image);//覆盖
                freePageBox(&page);//释放旧数据内存
                page = (PageBox*)malloc(sizeof(PageBox));
                DeleteList(list_res);//删除链表内容
                Node *node = StdDataInput(opBox);
                Node *cur = list->head;
                char *name = node->data->name;
                char *id = node->data->id;
                if(*(node->data->id) != '\0' && *(node->data->name) != '\0'){//以name和id查找
                    while(cur != nullptr){
                        if(strcmp(name,cur->data->name) == 0 && strcmp(id,cur->data->id) == 0){//找到了
                            InsertNode(list_res,CopyNode(cur));
                        }
                        cur = cur->next;
                    }
                }else if(*(node->data->id) != '\0'){//以id查找
                    while(cur != nullptr){
                        if(strcmp(id,cur->data->id) == 0){
                            InsertNode(list_res,CopyNode(cur));
                        }
                        cur = cur->next;
                    }
                }else if(*(node->data->name) != '\0'){//以name查找
                    while(cur != nullptr){
                        if(strcmp(name,cur->data->name) == 0){
                            InsertNode(list_res,CopyNode(cur));
                        }
                        cur = cur->next;
                    }
                }
                page = NewPageBox(list_res,show_size,height,width,NEXTNODE);
                ShowPage(opBox->son_img_left_up,page,CURPAGE,NEXTNODE);
                free(node);
            }
            if(In_range(opBox->pre_page_r,click_p,opBox->left_up) && page != nullptr){//点击上一页
                ShowPage(opBox->son_img_left_up,page,PREPAGE,NEXTNODE);
            }
            if(In_range(opBox->next_page_r,click_p,opBox->left_up) && page != nullptr){//点击下一页
                ShowPage(opBox->son_img_left_up,page,NEXTPAGE,NEXTNODE);
            }
            if(In_range(opBox->back_r,click_p,opBox->left_up)){//返回,结束此操作
                break;
            }
        }
    }
    freeList(&list_res);//别忘了释放内存......
    freePageBox(&page);
    return;
}
void Op5System(OperatorBox *opBox,List *list){//学生成绩统计
    ShowIMAGE(opBox->left_up,opBox->image);
    IMAGE *image = NewIMAGE((int)(opBox->height * ZOOM_H),(int)(opBox->width * ZOOM_W));
    StudentData *data = (StudentData*)malloc(sizeof(StudentData));
    data->id = (char *)"All";
    data->name = (char *)"All";
    data->score_sum = 0;
    data->score_size = opBox->data_size - 2;
    data->score = (int*)malloc(sizeof(int) * data->score_size);
    for(int i=0;i<data->score_size;i++){
        *(data->score + i) = 0;
    }
    Node *cur = list->head;
    while(cur != nullptr){
        for(int i=0;i<cur->data->score_size;i++){
            if(*(cur->data->score + i) != NAN){
                *(data->score + i) += *(cur->data->score + i);
            }
        }
        data->score_sum += cur->data->score_sum;
        cur = cur->next;
    }
    for(int i=0;i<data->score_size;i++){
        *(data->score + i) /= list->size == 0 ? 1 : list->size;//平均分
    }
    data->score_sum /= list->size == 0 ? 1 : list->size;//平均总分
    cur = NewNode(data);
    UseNodeFillIMAGE(image,cur,1,NEXTNODE);//平均数据就一行
    ShowIMAGE(opBox->son_img_left_up,image);
    Point click_p;
    while(true){
        if(IsMouseClicked(&click_p)){
            if(In_range(opBox->back_r,click_p,opBox->left_up)){
                break;
            }
        }
    }
    data->id = nullptr;//提前置空防止free常量区内存导致程序崩溃
    data->name = nullptr;
    freeNode(&cur);
    freeIMAGE(&image);
    return;
}
void Op6System(OperatorBox *opBox,List *list){//按id字典序升序排序
    ShowIMAGE(opBox->left_up,opBox->image);
    int height = (int)(opBox->height * ZOOM_H);
    int width = (int)(opBox->width * ZOOM_W);
    int size = height;
    List *list_res = CopyList(list);
    SortById(list_res);
    PageBox *page = NewPageBox(list_res,size,height,width,NEXTNODE);
    ShowPage(opBox->son_img_left_up,page,CURPAGE,NEXTNODE);
    Point click_p;
    while(true){
        if(IsMouseClicked(&click_p)){
            if(In_range(opBox->pre_page_r,click_p,opBox->left_up)){//上一页
                ShowPage(opBox->son_img_left_up,page,PREPAGE,NEXTNODE);
            }
            if(In_range(opBox->next_page_r,click_p,opBox->left_up)){//下一页
                ShowPage(opBox->son_img_left_up,page,NEXTPAGE,NEXTNODE);  
            }
            if(In_range(opBox->back_r,click_p,opBox->left_up)){
                break;
            }
        }
    }
    freePageBox(&page);
    freeList(&list_res);
    return;
}

void Op7System(OperatorBox *opBox,List *list){//输入学生信息
    ShowIMAGE(opBox->left_up,opBox->image);
    Point click_p;
    while(true){
        if(IsMouseClicked(&click_p)){//有鼠标点击
            if(In_range(opBox->special_r,click_p,opBox->left_up)){//第一次点击,开始输入数据
                Node *node = StdDataInput(opBox);
                if(strlen(node->data->id) != 0 && strlen(node->data->name) != 0){
                    InsertNode(list,node);//有输入name和id才是合法信息
                }
            }
            if(In_range(opBox->back_r,click_p,opBox->left_up)){//返回,结束此操作
                break;
            }
        }
    }
    return;
}
void Op8System(OperatorBox *opBox,List *list){//删除学生信息
    ShowIMAGE(opBox->left_up,opBox->image);
    Point click_p;
    while(true){
        if(IsMouseClicked(&click_p)){//有鼠标点击
            if(In_range(opBox->special_r,click_p,opBox->left_up)){//第一次点击,开始输入数据
                Node *node = StdDataInput(opBox);
                if(*(node->data->id) != '\0' && *(node->data->name) != '\0'){//有输入name,id
                    DeleteNode(list,node->data->name,node->data->id);//删除学生
                }
            }
            if(In_range(opBox->back_r,click_p,opBox->left_up)){//返回,结束此操作
                break;
            }
        }
    }
    return;
}
void Op9System(OperatorBox *opBox,List *list){//修改学生信息
    ShowIMAGE(opBox->left_up,opBox->image);
    Point click_p;
    while(true){
        if(IsMouseClicked(&click_p)){//有鼠标点击
            if(In_range(opBox->special_r,click_p,opBox->left_up)){//第一次点击,开始输入数据
                Node *node = StdDataInput(opBox);
                Node *cur = list->head;
                while(cur != nullptr){
                    if(strcmp(cur->data->name,node->data->name) == 0 && strcmp(cur->data->id,node->data->id) == 0){
                        int size = cur->data->score_size;
                        for(int i=0;i<size;i++){
                            if(*(node->data->score + i) != NAN){//有效输入才有必要改
                                *(cur->data->score + i) = *(node->data->score + i);
                            }
                        }
                        cur->data->score_sum = 0;
                        for(int i=0;i<size;i++){//更新总分
                            if(*(cur->data->score + i) != NAN){
                                cur->data->score_sum += *(cur->data->score + i);
                            }
                        }
                        break;//改后退出
                    }
                    cur = cur->next;
                }
            }
            if(In_range(opBox->back_r,click_p,opBox->left_up)){//返回,结束此操作
                break;
            }
        }
    }
    return;
}
void OperatorSystem(OperatorBox *opBox,List *list){//操作选择系统
    int op = opBox->op_type;
    switch(op){//确定具体操作
        case OP1:Op1System(opBox,list);break;
        case OP2:Op2System(opBox,list);break;
        case OP3:Op3System(opBox,list);break;
        case OP4:Op4System(opBox,list);break;
        case OP5:Op5System(opBox,list);break;
        case OP6:Op6System(opBox,list);break;
        case OP7:Op7System(opBox,list);break;
        case OP8:Op8System(opBox,list);break;
        case OP9:Op9System(opBox,list);break;
    }
    return;
}
struct Menu{//菜单
    char *path;//数据地址
    int height;
    int width;
    int op_size;//操作个数
    int data_size;//一行数据个数
    OperatorBox* op_arr;//操作数组
    IMAGE *image;
    Point left_up;
    Range save_r;//保存
};
Menu *NewMenu(char *path,int height,int width,int op_size,int data_size,
    Point left_up,Range save_r,OperatorBox *op_arr){//分配菜单内存
    Menu *menu = (Menu*)malloc(sizeof(Menu));
    menu->path = path;
    menu->height = height;
    menu->width = width;
    menu->op_size = op_size;
    menu->data_size = data_size;
    menu->left_up = left_up;
    menu->save_r = save_r;
    menu->op_arr = op_arr;
    menu->image = NewIMAGE(height,width);
    return menu;
}
void MenuSystem(Menu* menu){//菜单系统
    ShowIMAGE(menu->left_up,menu->image);//显示菜单图片
    Point click_p;
    List *list = NewList();
    StdDataRead(list,menu->path,menu->data_size);
    while(true){
        if(IsMouseClicked(&click_p)){//鼠标点击
            for(int i=0;i<menu->op_size;i++){//检测每个操作点击情况
                if(In_range((menu->op_arr + i)->op_r,click_p,menu->left_up)){//点中了
                    OperatorSystem(menu->op_arr + i,list);//操作选择
                    ShowIMAGE(menu->left_up,menu->image);//操作结束后覆盖
                    break;
                }
            }
            if(In_range(menu->save_r,click_p,menu->left_up)){
                break;
            }
        }
    }
    StdDataWrite(list,menu->path);
    freeList(&list);
    return;
}
#define STUDENT_SCORE_H
#endif