#include "StudentScore.h"
char StudentPath[] = "C:\\Users\\Public\\Documents\\StudentData.txt";//这个是账户数据地址
char TeacherPath[] = "C:\\Users\\Public\\Documents\\TeacherData.txt";
char dataPath[] = "C:\\Users\\Public\\Documents\\data.txt";//数据地址
char c_op_1[] = "Sort by Total Score";
char c_op_2[] = "Print Student Records";
char c_op_3[] = "Sort by Name";
char c_op_4[] = "Search Records";
char c_op_5[] = "Student Score Statistics";
char c_op_6[] = "Sort by Student ID";
char c_op_7[] = "Input Student Information";
char c_op_8[] = "Delete Student Information";
char c_op_9[] = "Modify Student Information";
char c_exit[] = "Exit";
char c_back[] = "Back";
char c_student[] = "Student";
char c_teacher[] = "Teacher";
char c_enter[] = "Enter";
char c_cancel[] = "Cancel";
char c_account[] = "Account";
char c_password[] = "Password";
char c_wrongInput[] = "Wrong Input";
char c_tooShort[] = "Too Short";
char c_register[] = "Register";
char c_login[] = "Login";
char c_save_quit[] = "Save&Quit";
char c_underline[] = "----------";
char c_name[] = "Name";
char c_id[] = "Id";
char c_score1[] = "Score1";
char c_score2[] = "Score2";
char c_score3[] = "Score3";
char c_score4[] = "Score4";
char c_score5[] = "Score5";
char c_score_sum[] = "Score_Sum";
char c_pre[] = "Pre";
char c_next[] = "Next";
char c_ave1[] = "Ave1";//平均分
char c_ave2[] = "Ave2";
char c_ave3[] = "Ave3";
char c_ave4[] = "Ave4";
char c_ave5[] = "Ave5";
char c_ave_sum[] = "Ave_Sum";
char c_about[] = "About";
char c_designer1[] = "Designer 1: HuangYiXiang";
char c_designer2[] = "Designer 2: XiaLeTian";
char c_university[] = "University: Hangzhou Dianzi University";
char c_major[] = "Major in Computer Science";
int menu_height = 30;
int menu_width = 90;
int reg_height = 20;
int reg_width = 40;
int log_height = 20;
int log_width = 40;
int blank_height = 60;
int blank_width = 80;
int max_input_size = MAXLEN;
int min_input_size = MINLEN;
int student_height = 10;
int student_width = 20;
int teacher_height = 10;
int teacher_width = 20;
int about_height = 20;
int about_width = 60;
int id_height = 20;
int id_width = 60;
int reg_fail_info_width = 20;
int reg_fail_info_height = 10;
int log_fail_info_width = 20;
int log_fail_info_height = 10;
int op_size_s = 6;//学生操作个数
int op_size_t = 9;//老师操作个数
int op_height = 20;//操作高
int op_width = 90;//操作宽
int op_data_size = 7;//7个数据，name,id,score1-5
int op_type_arr[] = {OP1,OP2,OP3,OP4,OP5,OP6,OP7,OP8,OP9};
String *str_op_1 = nullptr;
String *str_op_2 = nullptr;
String *str_op_3 = nullptr;
String *str_op_4 = nullptr;
String *str_op_5 = nullptr;
String *str_op_6 = nullptr;
String *str_op_7 = nullptr;
String *str_op_8 = nullptr;
String *str_op_9 = nullptr;
String *str_exit = nullptr;
String *str_student = nullptr;
String *str_teacher = nullptr;
String *str_enter = nullptr;
String *str_cancel = nullptr;
String *str_account = nullptr;
String *str_password = nullptr;
String *str_wrongInput = nullptr;//登录账号密码错误
String *str_tooShort = nullptr;//注册账号密码过短
String *str_register = nullptr;
String *str_login = nullptr;
String *str_underline = nullptr;
String *str_save_quit = nullptr;//menu中保存并退出
String *str_back = nullptr;//返回
String *str_name = nullptr;
String *str_id = nullptr;
String *str_score1 = nullptr;
String *str_score2 = nullptr;
String *str_score3 = nullptr;
String *str_score4 = nullptr;
String *str_score5 = nullptr;
String *str_score_sum = nullptr;
String *str_pre = nullptr;
String *str_next = nullptr;
String *str_ave1 = nullptr;
String *str_ave2 = nullptr;
String *str_ave3 = nullptr;
String *str_ave4 = nullptr;
String *str_ave5 = nullptr;
String *str_ave_sum = nullptr;
String* str_about = nullptr;
String* str_designer1 = nullptr;
String* str_designer2 = nullptr;
String* str_university = nullptr;
String* str_major = nullptr; 
Point left_up_all = {20,10};//全体图层偏移
Point about_left_up = {0 + left_up_all.x,0 + left_up_all.y};//id独立子图片
Point id_left_up = {0 + left_up_all.x,0 + left_up_all.y};
Point menu_left_up = {0 + left_up_all.x,0 + left_up_all.y};
Point reg_left_up = {0 + left_up_all.x,0 + left_up_all.y};
Point log_left_up = {0 + left_up_all.x,0 + left_up_all.y};
Point blank_left_up = {0 + left_up_all.x,0 + left_up_all.y};
Point student_left_up = {0,0};//内嵌子图片无需偏移
Point teacher_left_up = {30,0};
Point reg_fail_info_left_up = {10 + left_up_all.x,5 + left_up_all.y};
Point log_fail_info_left_up = {10 + left_up_all.x,5 + left_up_all.y};
Point op_left_up = {0 + left_up_all.x,0 + left_up_all.y};//op图片左上角
Point op_son_img_left_up = {0 + left_up_all.x,3 + left_up_all.y};//op独立子图片左上角
Point reg_title_begin_p = {17,1};
Point log_title_begin_p = {18,1};
Point wrongInput_begin_p = {5,5};
Point tooShort_begin_p = {5,5};
Point reg_account_line_begin_p = {25,6};
Point reg_password_line_begin_p = {25,8};
Point log_account_line_begin_p = {25,6};
Point log_password_line_begin_p = {25,8};
Point name_begin_p = {0,0};//英文提示字符Name显示位置
Point id_begin_p = {11,0};;
Point score1_begin_p = {22,0};
Point score2_begin_p = {33,0};
Point score3_begin_p = {44,0};
Point score4_begin_p = {55,0};
Point score5_begin_p = {66,0};
Point score_sum_begin_p = {77,0};
Point op_score_begin_p = {22,0};//方便清空数字提示
Point op_score_end_p = {86,0};
Point name_ul_begin_p = {0,2};//输入位置下划线
Point id_ul_begin_p = {11,2};
Point score1_ul_begin_p = {22,2};
Point score2_ul_begin_p = {33,2};
Point score3_ul_begin_p = {44,2};
Point score4_ul_begin_p = {55,2};
Point score5_ul_begin_p = {66,2};
Point op_ul_begin_p = {0,2};//方便清空下划线
Point op_ul_end_p = {75,2};
Point designer1_begin_p = {8,0};
Point designer2_begin_p = {10,2};
Point university_begin_p = {1,4};
Point major_begin_p = {8,6};
Range op_1_r = {{5,0},{23,0}};//老师操作点击范围
Range op_2_r = {{5,2},{25,2}};
Range op_3_r = {{5,4},{16,4}};
Range op_4_r = {{5,6},{18,6}};
Range op_5_r = {{5,8},{28,8}};
Range op_6_r = {{5,10},{22,10}};
Range op_7_r = {{5,12},{29,12}};
Range op_8_r = {{5,14},{30,14}};
Range op_9_r = {{5,16},{30,16}};
Range save_quit_r = {{5,18},{13,18}};
Range exit_r = {{5,21},{8,21}};
Range str_student_r = {{8,5},{14,5}};
Range str_teacher_r = {{8,5},{14,5}};
Range reg_account_r = {{10,6},{16,5}};//str_account字符串显示的位置
Range reg_password_r = {{9,8},{16,7}};//str_password字符串显示位置
Range log_account_r = {{10,6},{16,5}};
Range log_password_r = {{9,8},{16,7}};
Range reg_account_input_r = {{25,5},{35,5}};//账号输入位置
Range reg_password_input_r = {{25,7},{35,7}};//密码输入位置
Range reg_enter_r = {{5,15},{9,15}};
Range reg_cancel_r = {{31,15},{36,15}};
Range log_account_input_r = {{25,5},{35,5}};
Range log_password_input_r = {{25,7},{35,7}};
Range log_enter_r = {{5,15},{9,15}};
Range log_cancel_r = {{31,15},{36,15}};
Range student_r = 
{student_left_up,{student_left_up.x + student_width - 1,student_left_up.y + student_height - 1}};
Range teacher_r = 
{teacher_left_up,{teacher_left_up.x + teacher_width - 1,teacher_left_up.y + teacher_height - 1}};
Range about_r = {{(student_width + teacher_left_up.x) / 2,about_height / 3 * 2},
{(student_width + teacher_left_up.x) / 2 + 4,about_height - 1}};//关于界面点击范围
Range about_back_r = {{about_width / 3,about_height / 2},{about_width / 3 + 3,about_height / 2}};
Range reg_fail_info_enter_r = {{8,8},{12,8}};
Range log_fail_info_enter_r = {{8,8},{12,8}};
Range name_input_r = {{0,1},{9,1}};
Range id_input_r = {{11,1},{20,1}};
Range score1_input_r = {{22,1},{31,1}};
Range score2_input_r = {{33,1},{42,1}};
Range score3_input_r = {{44,1},{53,1}};
Range score4_input_r = {{55,1},{64,1}};
Range score5_input_r = {{66,1},{75,1}};
Range op_data_r[] = 
{name_input_r,id_input_r,score1_input_r,score2_input_r,score3_input_r,score4_input_r,score5_input_r};
Range op_special_r = {{80,1},{80,1}};//特殊功能键
Range op_back_r = {{80,op_height - 1},{83,op_height - 1}};//返回键
Range op_pre_page_r = {{op_width / 2 - 4,op_height - 1},{op_width / 2 - 2,op_height - 1}};
Range op_next_page_r = {{op_width / 2 ,op_height - 1},{op_width / 2 + 3,op_height - 1}};
Range op_r_arr[MAXOP] = {op_1_r,op_2_r,op_3_r,op_4_r,op_5_r,op_6_r,op_7_r,op_8_r,op_9_r};
IMAGE *reg_image = nullptr;//注册图片
IMAGE *log_image = nullptr;//登录图片
IMAGE *blank_image = nullptr;//空白图片
IMAGE *student_image = nullptr;//学生身份选择图片
IMAGE *teacher_image = nullptr;//老师身份选择图片
IMAGE *reg_fail_info_image = nullptr;//注册失败提示框
IMAGE *log_fail_info_image = nullptr;//登录失败提示框
IMAGE *op_image = nullptr;//操作的通用图片模板，在此基础上修改
InfomationBox *reg_fail_info = nullptr;//注册失败提示框
InfomationBox *log_fail_info = nullptr;//登录失败提示框
AboutBox *about = nullptr;//关于系统
IdentityBox *idBox = nullptr;
RegisterBox *reg = nullptr;//注册窗口
LoginBox *login = nullptr;//登录窗口
OperatorBox op_arr[MAXOP];//操作数组，老师0 - 8，学生0 - 5
Menu *teacher_menu = nullptr;//老师菜单
Menu *student_menu = nullptr;//学生菜单
int main() {
	HideCursor();
	CloseKeyboardInput();
	OpenMouseInput();
	for(int i=0;i<MAXOP;i++){//初始化9个操作
		InitOperatorBox(op_arr + i,op_height,op_width,op_data_size,op_type_arr[i],op_r_arr[i]
		,op_special_r,op_back_r,op_next_page_r,op_pre_page_r,op_data_r,op_left_up,op_son_img_left_up);
	}
	op_arr[3].data_size = 2;//op4只能输入name和id
	op_arr[7].data_size = 2;//op8只能输入name和id
	teacher_menu = NewMenu(dataPath,menu_height,menu_width,op_size_t,op_data_size,menu_left_up,save_quit_r,op_arr);
	student_menu = NewMenu(dataPath,menu_height,menu_width,op_size_s,op_data_size,menu_left_up,save_quit_r,op_arr);
	reg_image = NewIMAGE(reg_height,reg_width);
	log_image = NewIMAGE(log_height,log_width);
	blank_image = NewIMAGE(blank_height,blank_width);
	student_image = NewIMAGE(student_height,student_width);
	teacher_image = NewIMAGE(teacher_height,teacher_width);
	reg_fail_info_image = NewIMAGE(reg_fail_info_height,reg_fail_info_width);
	log_fail_info_image = NewIMAGE(log_fail_info_height,log_fail_info_width);
	op_image = NewIMAGE(op_height,op_width);
	about = NewAbout(about_height,about_width,about_left_up,about_r,about_back_r);
	InsertPIX(op_image,'+',op_special_r.begin_p.x,op_special_r.begin_p.y);
	FillIMAGE(student_image,{0,0},{student_width - 1,student_height - 1},'*');//加边框
	FillIMAGE(student_image,{1,1},{student_width - 2,student_height - 2},' ');
	FillIMAGE(teacher_image,{0,0},{teacher_width - 1,teacher_height - 1},'*');
	FillIMAGE(teacher_image,{1,1},{teacher_width - 2,teacher_height - 2},' ');
	FillIMAGE(reg_image,{0,0},{reg_width - 1,reg_height - 1},'*');
	FillIMAGE(reg_image,{1,1},{reg_width - 2,reg_height - 2},' ');
	FillIMAGE(log_image,{0,0},{log_width - 1,log_height - 1},'*');
	FillIMAGE(log_image,{1,1},{log_width - 2,log_height - 2},' ');
	FillIMAGE(reg_fail_info_image,{0,0},{reg_fail_info_width - 1,reg_fail_info_height - 1},'*');
	FillIMAGE(reg_fail_info_image,{1,1},{reg_fail_info_width - 2,reg_fail_info_height - 2},' ');
	FillIMAGE(log_fail_info_image,{0,0},{log_fail_info_width - 1,log_fail_info_height - 1},'*');
	FillIMAGE(log_fail_info_image,{1,1},{log_fail_info_width - 2,log_fail_info_height - 2},' ');
	reg_fail_info = (InfomationBox*)malloc(sizeof(InfomationBox));
	log_fail_info = (InfomationBox*)malloc(sizeof(InfomationBox));
	reg_fail_info->height = reg_fail_info_height;
	reg_fail_info->width = reg_fail_info_width;
	reg_fail_info->Enter_r = reg_fail_info_enter_r;
	reg_fail_info->left_up = reg_fail_info_left_up;
	reg_fail_info->image = reg_fail_info_image;
	log_fail_info->height = log_fail_info_height;
	log_fail_info->width = log_fail_info_width;
	log_fail_info->Enter_r = log_fail_info_enter_r;
	log_fail_info->left_up = log_fail_info_left_up;
	log_fail_info->image = log_fail_info_image;
	reg = (RegisterBox*)malloc(sizeof(RegisterBox));
	reg->account_input_r = reg_account_input_r;
	reg->password_input_r = reg_password_input_r;
	reg->enter_r = reg_enter_r;
	reg->cancel_r = reg_cancel_r;
	reg->height = reg_height;
	reg->width = reg_width;
	reg->left_up = reg_left_up;
	reg->max_input_size = max_input_size;
	reg->min_input_size = min_input_size;
	reg->register_img = reg_image;
	reg->infoBox = reg_fail_info;
	login = (LoginBox*)malloc(sizeof(LoginBox));
	login->account_input_r = log_account_input_r;
	login->password_input_r = log_password_input_r;
	login->enter_r = log_enter_r;
	login->cancel_r = log_cancel_r;
	login->height = log_height;
	login->width = log_width;
	login->left_up = log_left_up;
	login->login_img = log_image;
	login->max_input_size = max_input_size;
	login->infoBox = log_fail_info;
	str_op_1 = TransPcharToString(c_op_1);
	str_op_2 = TransPcharToString(c_op_2);
	str_op_3 = TransPcharToString(c_op_3);
	str_op_4 = TransPcharToString(c_op_4);
	str_op_5 = TransPcharToString(c_op_5);
	str_op_6 = TransPcharToString(c_op_6);
	str_op_7 = TransPcharToString(c_op_7);
	str_op_8 = TransPcharToString(c_op_8);
	str_op_9 = TransPcharToString(c_op_9);
	str_save_quit = TransPcharToString(c_save_quit);
	str_exit = TransPcharToString(c_exit);
	str_back = TransPcharToString(c_back);
	str_student = TransPcharToString(c_student);
	str_teacher = TransPcharToString(c_teacher);
	str_enter = TransPcharToString(c_enter);
	str_cancel = TransPcharToString(c_cancel);
	str_account = TransPcharToString(c_account);
	str_password = TransPcharToString(c_password);
	str_wrongInput = TransPcharToString(c_wrongInput);
	str_tooShort = TransPcharToString(c_tooShort);
	str_register = TransPcharToString(c_register);
	str_login = TransPcharToString(c_login);
	str_underline = TransPcharToString(c_underline);
	str_name = TransPcharToString(c_name);
	str_id = TransPcharToString(c_id);
	str_score1 = TransPcharToString(c_score1);
	str_score2 = TransPcharToString(c_score2);
	str_score3 = TransPcharToString(c_score3);
	str_score4 = TransPcharToString(c_score4);
	str_score5 = TransPcharToString(c_score5);
	str_score_sum = TransPcharToString(c_score_sum);
	str_pre = TransPcharToString(c_pre);
	str_next = TransPcharToString(c_next);
	str_ave1 = TransPcharToString(c_ave1);
	str_ave2 = TransPcharToString(c_ave2);
	str_ave3 = TransPcharToString(c_ave3);
	str_ave4 = TransPcharToString(c_ave4);
	str_ave5 = TransPcharToString(c_ave5);
	str_ave_sum = TransPcharToString(c_ave_sum);
	str_about = TransPcharToString(c_about);
	str_designer1 = TransPcharToString(c_designer1);
	str_designer2 = TransPcharToString(c_designer2);
	str_university = TransPcharToString(c_university);
	str_major = TransPcharToString(c_major);
	Insert_String_to_IMAGE(str_op_1,teacher_menu->image,op_1_r.begin_p);
	Insert_String_to_IMAGE(str_op_2,teacher_menu->image,op_2_r.begin_p);
	Insert_String_to_IMAGE(str_op_3,teacher_menu->image,op_3_r.begin_p);
	Insert_String_to_IMAGE(str_op_4,teacher_menu->image,op_4_r.begin_p);
	Insert_String_to_IMAGE(str_op_5,teacher_menu->image,op_5_r.begin_p);
	Insert_String_to_IMAGE(str_op_6,teacher_menu->image,op_6_r.begin_p);
	Insert_String_to_IMAGE(str_op_7,teacher_menu->image,op_7_r.begin_p);
	Insert_String_to_IMAGE(str_op_8,teacher_menu->image,op_8_r.begin_p);
	Insert_String_to_IMAGE(str_op_9,teacher_menu->image,op_9_r.begin_p);
	Insert_String_to_IMAGE(str_save_quit,teacher_menu->image,save_quit_r.begin_p);
	Insert_String_to_IMAGE(str_op_1,student_menu->image,op_1_r.begin_p);
	Insert_String_to_IMAGE(str_op_2,student_menu->image,op_2_r.begin_p);
	Insert_String_to_IMAGE(str_op_3,student_menu->image,op_3_r.begin_p);
	Insert_String_to_IMAGE(str_op_4,student_menu->image,op_4_r.begin_p);
	Insert_String_to_IMAGE(str_op_5,student_menu->image,op_5_r.begin_p);
	Insert_String_to_IMAGE(str_op_6,student_menu->image,op_6_r.begin_p);
	Insert_String_to_IMAGE(str_save_quit,student_menu->image,save_quit_r.begin_p);
	Insert_String_to_IMAGE(str_student,student_image,str_student_r.begin_p);
	Insert_String_to_IMAGE(str_teacher,teacher_image,str_teacher_r.begin_p);
	Insert_String_to_IMAGE(str_enter,reg_image,reg_enter_r.begin_p);
	Insert_String_to_IMAGE(str_cancel,reg_image,reg_cancel_r.begin_p);
	Insert_String_to_IMAGE(str_account,reg_image,reg_account_r.begin_p);
	Insert_String_to_IMAGE(str_password,reg_image,reg_password_r.begin_p);
	Insert_String_to_IMAGE(str_enter,log_image,log_enter_r.begin_p);
	Insert_String_to_IMAGE(str_cancel,log_image,log_cancel_r.begin_p);
	Insert_String_to_IMAGE(str_account,log_image,log_account_r.begin_p);
	Insert_String_to_IMAGE(str_password,log_image,log_password_r.begin_p);
	Insert_String_to_IMAGE(str_register,reg_image,reg_title_begin_p);
	Insert_String_to_IMAGE(str_login,log_image,log_title_begin_p);
	Insert_String_to_IMAGE(str_enter,reg_fail_info_image,reg_fail_info_enter_r.begin_p);
	Insert_String_to_IMAGE(str_tooShort,reg_fail_info_image,tooShort_begin_p);
	Insert_String_to_IMAGE(str_enter,log_fail_info_image,log_fail_info_enter_r.begin_p);
	Insert_String_to_IMAGE(str_wrongInput,log_fail_info_image,wrongInput_begin_p);
	Insert_String_to_IMAGE(str_underline,reg_image,reg_account_line_begin_p);
	Insert_String_to_IMAGE(str_underline,reg_image,reg_password_line_begin_p);
	Insert_String_to_IMAGE(str_underline,log_image,log_account_line_begin_p);
	Insert_String_to_IMAGE(str_underline,log_image,log_password_line_begin_p);
	Insert_String_to_IMAGE(str_back,op_image,op_back_r.begin_p);
	Insert_String_to_IMAGE(str_name,op_image,name_begin_p);
	Insert_String_to_IMAGE(str_id,op_image,id_begin_p);
	Insert_String_to_IMAGE(str_score1,op_image,score1_begin_p);
	Insert_String_to_IMAGE(str_score2,op_image,score2_begin_p);
	Insert_String_to_IMAGE(str_score3,op_image,score3_begin_p);
	Insert_String_to_IMAGE(str_score4,op_image,score4_begin_p);
	Insert_String_to_IMAGE(str_score5,op_image,score5_begin_p);
	Insert_String_to_IMAGE(str_score_sum,op_image,score_sum_begin_p);
	Insert_String_to_IMAGE(str_underline,op_image,name_ul_begin_p);
	Insert_String_to_IMAGE(str_underline,op_image,id_ul_begin_p);
	Insert_String_to_IMAGE(str_underline,op_image,score1_ul_begin_p);
	Insert_String_to_IMAGE(str_underline,op_image,score2_ul_begin_p);
	Insert_String_to_IMAGE(str_underline,op_image,score3_ul_begin_p);
	Insert_String_to_IMAGE(str_underline,op_image,score4_ul_begin_p);
	Insert_String_to_IMAGE(str_underline,op_image,score5_ul_begin_p);
	Insert_String_to_IMAGE(str_pre,op_image,op_pre_page_r.begin_p);
	Insert_String_to_IMAGE(str_next,op_image,op_next_page_r.begin_p);
	Insert_String_to_IMAGE(str_designer1,about->image,designer1_begin_p);
	Insert_String_to_IMAGE(str_designer2,about->image,designer2_begin_p);
	Insert_String_to_IMAGE(str_university,about->image,university_begin_p);
	Insert_String_to_IMAGE(str_major,about->image,major_begin_p);
	Insert_String_to_IMAGE(str_back,about->image,about_back_r.begin_p);
	idBox = NewIdentityBox(id_height,id_width,id_left_up,student_r,teacher_r,about);
	Insert_String_to_IMAGE(str_about,idBox->image,about_r.begin_p);
	InsertIMAGE(student_image,idBox->image,student_left_up.x,student_left_up.y);
	InsertIMAGE(teacher_image,idBox->image,teacher_left_up.x,teacher_left_up.y);
	for(int i=0;i<MAXOP;i++){
		CopyIMAGE(op_image,op_arr[i].image);
	}
	/*下面是对op1-9图片的个性化修改*/
	FillIMAGE(op_arr[0].image,op_ul_begin_p,op_ul_end_p,' ');
	InsertPIX(op_arr[0].image,'v',op_special_r.begin_p.x,op_special_r.begin_p.y);//v表示降序，^表示升序
	FillIMAGE(op_arr[1].image,op_ul_begin_p,op_ul_end_p,' ');
	InsertPIX(op_arr[1].image,' ',op_special_r.begin_p.x,op_special_r.begin_p.y);
	FillIMAGE(op_arr[2].image,op_ul_begin_p,op_ul_end_p,' ');
	InsertPIX(op_arr[2].image,' ',op_special_r.begin_p.x,op_special_r.begin_p.y);
	FillIMAGE(op_arr[3].image,score1_ul_begin_p,op_ul_end_p,' ');//清空score1-5下划线
	FillIMAGE(op_arr[4].image,op_ul_begin_p,op_ul_end_p,' ');
	FillIMAGE(op_arr[4].image,op_score_begin_p,op_score_end_p,' ');
	FillIMAGE(op_arr[4].image,op_pre_page_r.begin_p,op_pre_page_r.end_p,' ');//就一行，不需要换页
	FillIMAGE(op_arr[4].image,op_next_page_r.begin_p,op_next_page_r.end_p,' ');
	InsertPIX(op_arr[4].image,' ',op_special_r.begin_p.x,op_special_r.begin_p.y);
	Insert_String_to_IMAGE(str_ave1,op_arr[4].image,score1_begin_p);//替换成平均分提示
	Insert_String_to_IMAGE(str_ave2,op_arr[4].image,score2_begin_p);
	Insert_String_to_IMAGE(str_ave3,op_arr[4].image,score3_begin_p);
	Insert_String_to_IMAGE(str_ave4,op_arr[4].image,score4_begin_p);
	Insert_String_to_IMAGE(str_ave5,op_arr[4].image,score5_begin_p);
	Insert_String_to_IMAGE(str_ave_sum,op_arr[4].image,score_sum_begin_p);
	FillIMAGE(op_arr[5].image,op_ul_begin_p,op_ul_end_p,' ');
	InsertPIX(op_arr[5].image,' ',op_special_r.begin_p.x,op_special_r.begin_p.y);
	FillIMAGE(op_arr[6].image,op_pre_page_r.begin_p,op_pre_page_r.end_p,' ');
	FillIMAGE(op_arr[6].image,op_next_page_r.begin_p,op_next_page_r.end_p,' ');
	FillIMAGE(op_arr[7].image,score1_ul_begin_p,op_ul_end_p,' ');
	FillIMAGE(op_arr[7].image,op_pre_page_r.begin_p,op_pre_page_r.end_p,' ');
	FillIMAGE(op_arr[7].image,op_next_page_r.begin_p,op_next_page_r.end_p,' ');
	FillIMAGE(op_arr[8].image,op_pre_page_r.begin_p,op_pre_page_r.end_p,' ');
	FillIMAGE(op_arr[8].image,op_next_page_r.begin_p,op_next_page_r.end_p,' ');
	Point click_p;
	bool click_student = false;
	bool click_teacher = false;
	while(true){
		ShowIMAGE(blank_left_up,blank_image);//清空屏幕
		int id = IdentityChooseSystem(idBox);
		ShowIMAGE(blank_left_up,blank_image);
		int regOrLogin = RegOrLogin(TeacherPath,StudentPath,id);
		if(regOrLogin == REG){//注册
			if(id == TEACHER){//填老师数据地址
				reg->writePath = TeacherPath;
			}else{//填学生数据地址
				reg->writePath = StudentPath;
			}
			bool regResult = RegisterSystem(reg);
			ShowIMAGE(blank_left_up,blank_image);
			if(regResult == true){//注册成功
				if(id == TEACHER){//进入老师系统
					MenuSystem(teacher_menu);
				}else{//进入学生系统
					MenuSystem(student_menu);
				}
			}
		}else{//登录
			if(id == TEACHER){
				login->readPath = TeacherPath;
			}else{
				login->readPath = StudentPath;
			}
			bool logResult = LoginSystem(login);
			ShowIMAGE(blank_left_up,blank_image);
			if(logResult == true){//登录成功
				if(id == TEACHER){//进入老师系统
					MenuSystem(teacher_menu);
				}else{//进入学生系统
					MenuSystem(student_menu);
				}
			}
		}
	}
	return 0;
}