#include "Activity.h"
#include "Venue.h"
#include <sstream>
#include <memory>
#include <limits>
#include <iostream>

// 静态函数
// 验证时间合法
static bool check_time(const std::string& time);

// 验证结束时间晚于开始时间
static bool check_start_end(const std::string& start_time, const std::string& end_time);

// 验证日期合法
static bool check_date(const std::string& date);

// 验证编号符合要求
static bool check_id(const std::string& id, const std::string& initial);

// 输入不得为空的字符串
std::string inputstring_must(const std::string& input);

// 输入正整数
int inputint_positive(const std::string& str);

// 输入时间
std::string input_time(const std::string& str);

// 输入开始时间和结束时间
void input_start_end(std::string& start_time, std::string& end_time);

// 输入日期
std::string input_date(const std::string& str);

// 输入活动编号
std::string input_id(const std::string& act_type, const std::string& requiredPrefix, std::vector<Activity*>& activities);




// 验证时间合法
bool check_time(const std::string& time) {
  if (time.length() != 5) {
    return false;
  }

  if (time[2] != ':') {
    return false;
  }

  if (!isdigit(time[0]) || !isdigit(time[1])) {
    return false;
  }
  int hour = std::stoi(time.substr(0, 2));
  if (hour < 0 || hour > 23) {
    return false;
  }

  if (!isdigit(time[3]) || !isdigit(time[4])) {
    return false;
  }
  int minute = std::stoi(time.substr(3, 2));
  if (minute < 0 || minute > 59) {
    return false;
  }

  return true;
}

// 验证结束时间晚于开始时间
bool check_start_end(const std::string& start_time, const std::string& end_time) {
  int start_hour = std::stoi(start_time.substr(0, 2));
  int start_min = std::stoi(start_time.substr(3, 2));
  int end_hour = std::stoi(end_time.substr(0, 2));
  int end_min = std::stoi(end_time.substr(3, 2));

  if (end_hour < start_hour) {
    return false;
  }
  if (end_hour == start_hour && end_min <= start_min) {
    return false;
  }
  return true;
}

// 验证日期合法
bool check_date(const std::string& date) {
  if (date.length() != 10) {
    std::cout << "日期格式必须为YYYY-MM-DD" << std::endl;
    return false;
  }
  if (date[4] != '-' || date[7] != '-') {
    std::cout << "日期格式必须为YYYY-MM-DD" << std::endl;
    return false;
  }

  for (int i = 0; i < 10; i++) {
    if (i == 4 || i == 7) {
      continue;
    }
    if (!isdigit(date[i])) {
      std::cout << "日期格式必须为YYYY-MM-DD" << std::endl;
      return false;
    }
  }

  int year = std::stoi(date.substr(0, 4));
  int month = std::stoi(date.substr(5, 2));
  int day = std::stoi(date.substr(8, 2));

  if (year < 2020 || year > 2030) {
    std::cout << "年份需要在2020到2030以内" << std::endl;
    return false;
  }
  if (month < 1 || month > 12) {
    std::cout << "输入日期非法" << std::endl;
    return false;
  }

  int maxday;
  if (month == 2) {
    bool run = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0); // 闰年
    if (run) {
      maxday = 29;
    }
    else {
      maxday = 28;
    }
  }
  else if (month == 4 || month == 6 || month == 9 || month == 11) {
    maxday = 30;
  }
  else {
    maxday = 31;
  }

  if (day < 1 || day > maxday) {
    std::cout << "输入日期非法" << std::endl;
    return false;
  }

  return true;
}

// 验证编号符合要求
bool check_id(const std::string& id, const std::string& initial) {
  if (id.empty()) {
    return false;
  }
  return id.substr(0, 1) == initial;
}

// 输入不得为空的字符串
std::string inputstring_must(const std::string& str) {
  int attemptCount = 0;
  while (true) {
    std::string input;
    std::cout << str;
    std::getline(std::cin, input);
    if (!input.empty()) {
      return input;
    }

    attemptCount++;
    if (attemptCount >= 3) {
      std::cout << "连续输入无效退出创建" << std::endl;
      return "";
    }

    if (attemptCount == 2) {
      std::cout << "若这次输入仍然无效将退出创建" << std::endl;
    }
    else {
      std::cout << "此项为必填项，请输入有效内容" << std::endl;
    }
  }
}

// 输入正整数
int inputint_positive(const std::string& str) {
  int attemptCount = 0;
  while (true) {
    int value;
    std::cout << str;
    std::cin >> value;
    if (std::cin.fail() || value <= 0) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      attemptCount++;

      if (attemptCount >= 3) {
        std::cout << "连续输入无效退出创建" << std::endl;
        return -1;
      }

      if (attemptCount == 2) {
        std::cout << "若这次输入仍然无效将退出创建" << std::endl;
      }
      else {
        std::cout << "请输入大于0的正整数" << std::endl;
      }
    }
    else {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      return value;
    }
  }
}

// 输入时间
std::string input_time(const std::string& str) {
  while (true) {
    std::string time;
    std::cout << str;
    std::getline(std::cin, time);
    if (check_time(time)) {
      return time;
    }
    std::cout << "时间格式错误，请输入HH:MM格式的时间" << std::endl;
  }
}

// 输入开始时间和结束时间
void input_start_end(std::string& start_time, std::string& end_time) {
  while (true) {
    start_time = input_time("请输入HH:MM格式的开始时间:");
    end_time = input_time("请输入HH:MM格式的结束时间:");

    if (check_start_end(start_time, end_time)) {
      break;
    }
    std::cout << "结束时间必须晚于开始时间,请重新输入" << std::endl;
  }
}

// 输入日期
std::string input_date(const std::string& str) {
  int attemptCount = 0;
  while (true) {
    std::string date;
    std::cout << str;
    std::getline(std::cin, date);
    if (date.empty()) {
      attemptCount++;
      if (attemptCount >= 3) {
        return "";
      }

      if (attemptCount == 2) {
        std::cout << "若这次输入仍然无效将退出创建" << std::endl;
      }
      else {
        std::cout << "此项为必填项，请输入有效内容" << std::endl;
      }
      continue;
    }

    if (check_date(date)) {
      return date;
    }

    attemptCount++;
    std::cout << "日期格式错误,请输入YYYY-MM-DD格式的合法日期" << std::endl;

    if (attemptCount >= 3) {
      std::cout << "连续输入无效退出创建" << std::endl;
      return "";
    }

    if (attemptCount == 2) {
      std::cout << "若这次输入仍然无效将退出创建" << std::endl;
    }
  }
}

// 输入活动编号
std::string input_id(const std::string& act_type, const std::string& requiredPrefix, std::vector<Activity*>& activities) {
  int attemptCount = 0;
  while (true) {
    std::string id = inputstring_must("请输入活动编号（必须以" + requiredPrefix + "开头）: ");
    if (id.empty()) {
      return "";
    }

    if (!check_id(id, requiredPrefix)) {
      std::cout << "活动编号格式错误," << act_type << "的编号必须以" << requiredPrefix << "开头" << std::endl;
      attemptCount++;
    }
    else if (Activity::query_activity_id(activities, id)) {
      std::cout << "活动编号已存在,请重新输入" << std::endl;
      attemptCount++;
    }
    else {
      return id;
    }

    if (attemptCount >= 3) {
      std::cout << "连续输入无效将退出创建" << std::endl;
      return "";
    }

    if (attemptCount == 2) {
      std::cout << "若这次输入仍然无效将退出创建" << std::endl;
    }
  }
}





// 活动类
// 构造函数
Activity::Activity(const std::string& input_activity_id, const std::string& input_activity_name, const std::string& input_organizer, int input_attendees, const std::string& input_start_time, const std::string& input_end_time, const std::string& input_activity_date) : activity_id(input_activity_id), activity_name(input_activity_name), organizer(input_organizer), attendees(input_attendees), start_time(input_start_time), end_time(input_end_time), activity_date(input_activity_date), venue_id("") {
}

// 获取变量
std::string Activity::get_activity_id() const {
  return activity_id;
}

std::string Activity::get_activity_name() const {
  return activity_name;
}

std::string Activity::get_organizer() const {
  return organizer;
}

int Activity::get_attendees() const {
  return attendees;
}

std::string Activity::get_start_time() const {
  return start_time;
}

std::string Activity::get_end_time() const {
  return end_time;
}

std::string Activity::get_activity_date() const {
  return activity_date;
}

std::string Activity::get_venue_id() const {
  return venue_id;
}

// 设置变量
void Activity::set_activity_id(const std::string& input_activity_id) {
  activity_id = input_activity_id;
}

void Activity::set_activity_name(const std::string& input_activity_name) {
  activity_name = input_activity_name;
}

void Activity::set_organizer(const std::string& input_organizer) {
  organizer = input_organizer;
}

void Activity::set_attendees(int input_attendees) {
  attendees = input_attendees;
}

void Activity::set_start_time(const std::string& input_start_time) {
  start_time = input_start_time;
}

void Activity::set_end_time(const std::string& input_end_time) {
  end_time = input_end_time;
}

void Activity::set_activity_date(const std::string& input_activity_date) {
  activity_date = input_activity_date;
}

void Activity::set_venue_id(const std::string& input_venue_id) {
  venue_id = input_venue_id;
}

// 显示活动信息
void Activity::display() const {
  std::cout << "活动编号:" << activity_id << std::endl;
  std::cout << "活动名称:" << activity_name << std::endl;
  std::cout << "主办方:" << organizer << std::endl;
  std::cout << "预计人数:" << attendees << std::endl;
  std::cout << "活动日期:" << activity_date << std::endl;
  std::cout << "开始时间:" << start_time << std::endl;
  std::cout << "结束时间:" << end_time << std::endl;
  if (!venue_id.empty()) {
    std::cout << "预约场地:" << venue_id << std::endl;
  }
  else { // 没有预约
    std::cout << "预约场地:未预约" << std::endl;
  }
}

// 保存到文件
void Activity::save_file(std::ostream& out) const {
  out << activity_id << "|" << activity_name << "|" << organizer << "|" << attendees << "|" << start_time << "|" << end_time << "|" << activity_date << "|" << venue_id << "|";
}

// 从文件加载
void Activity::load_file(std::istream& in) {
  std::string str;
  if (std::getline(in, str)) {
    std::stringstream ss(str);
    std::string token;

    std::getline(ss, token, '|');
    activity_id = token;
    std::getline(ss, token, '|');
    activity_name = token;
    std::getline(ss, token, '|');
    organizer = token;
    std::getline(ss, token, '|');
    attendees = std::stoi(token);
    std::getline(ss, token, '|');
    start_time = token;
    std::getline(ss, token, '|');
    end_time = token;
    std::getline(ss, token, '|');
    activity_date = token;
    std::getline(ss, token, '|');
    venue_id = token;
  }
}

// 从字符串加载
void Activity::load_string(std::stringstream& ss) {
  std::string token;
  std::getline(ss, token, '|');
  activity_id = token;
  std::getline(ss, token, '|');
  activity_name = token;
  std::getline(ss, token, '|');
  organizer = token;

  std::getline(ss, token, '|');
  std::getline(ss, token, '|');

  attendees = std::stoi(token);

  std::getline(ss, token, '|');
  start_time = token;
  std::getline(ss, token, '|');
  end_time = token;
  std::getline(ss, token, '|');
  activity_date = token;
  venue_id = "";
}

// 预约场地
bool Activity::book_venue(std::vector<Venue>& venues, const std::string& venue_id) {
  if (!this->venue_id.empty()) {
    std::cout << "预约失败：活动已经预约了场地" << this->venue_id << std::endl;
    return false;
  }

  Venue* venue = Venue::findVenue(venues, venue_id);
  if (!venue) {
    std::cout << "预约失败：场地不存在" << std::endl;
    return false;
  }

  if (!check_venue(venue->get_capacity(), venue->get_facilities())) { // 检查场地是否满足需求
    std::cout << "预约失败：场地不满足活动需求" << std::endl;
    return false;
  }

  // 预约
  if (venue->addBooking(activity_id, activity_name, organizer, attendees, activity_date, start_time, end_time)) {
    this->venue_id = venue_id;
    std::cout << "预约成功，活动" << activity_id << "已预约场地" << venue_id << std::endl;
    return true;
  }

  return false;
}

// 取消预约
bool Activity::cancel_booking(std::vector<Venue>& venues) {
  if (venue_id.empty()) {
    std::cout << "该活动未预约场地，无需取消场地预约" << std::endl;
    return false;
  }

  Venue* venue = Venue::findVenue(venues, venue_id);
  if (!venue) {
    std::cout << "该场地不存在" << std::endl;
    return false;
  }

  if (venue->cancel_booking(activity_id)) {
    std::cout << "活动" << activity_id << "已取消场地" << venue_id << "的预约" << std::endl;
    this->venue_id = "";
    return true;
  }

  std::cout << "未找到预约记录" << std::endl;
  return false;
}

// 检查是否预约
bool Activity::check_booked() const {
  return !venue_id.empty();
}

// 加载活动文件
std::vector<Activity*> Activity::load_total_activity(const std::string& filename) {
  std::vector<Activity*> activities;
  std::ifstream f(filename);

  if (!f.is_open()) {
    std::cout << "无法打开活动文件 " << filename << std::endl;
    return activities;
  }

  std::string line;
  while (std::getline(f, line)) {
    std::stringstream ss(line);
    std::string token;
    if (std::getline(ss, token, '|')) {
      Activity* activity = nullptr;

      std::stringstream ss2(line);
      std::string activity_id = token;
        
      if (activity_id.substr(0, 1) == "L") { // 讲座
        activity = new Lecture();
      }
      else if (activity_id.substr(0, 1) == "C") { // 社团活动
        activity = new Clubactivity();
      }
      else if (activity_id.substr(0, 1) == "S") { //体育比赛
        activity = new Sportscompetition();
      }
        
      if (activity) {
        activity->load_string(ss2);
        activities.push_back(activity);
      }
    }
  }

  f.close();
  std::cout << "成功加载" << activities.size() << "个活动" << std::endl;
  return activities;
}

// 保存活动文件
bool Activity::save_total_activity(const std::vector<Activity*>& activities, const std::string& filename) {
  std::ofstream f(filename);

  if (!f.is_open()) {
    std::cout << "无法创建活动文件" << filename << std::endl;
    return false;
  }

  for (const auto& activity : activities) {
    activity->save_file(f);
    f << std::endl;
  }

  f.close();
  std::cout << "成功保存活动数据到文件" << filename << std::endl;
  return true;
}

// 编号查找活动
Activity* Activity::query_activity_id(std::vector<Activity*>& activities, const std::string& activity_id) {
  for (auto& activity : activities) {
    if (activity->get_activity_id() == activity_id) {
      return activity;
    }
  }
  return nullptr;
}

// 删除活动
void Activity::delete_activity(std::vector<Activity*>& activities) {
  for (auto& activity : activities) {
    delete activity;
  }
  activities.clear();
}

// 类型查找活动
std::vector<Activity*> Activity::query_activity_type(std::vector<Activity*>& activities, const std::string& act_type) {
  std::vector<Activity*> result;
  for (auto& activity : activities) {
    if (activity->get_activity_type() == act_type) {
      result.push_back(activity);
    }
  }
  return result;
}

// 场地查找活动
std::vector<Activity*> Activity::query_activity_venue(std::vector<Activity*>& activities, const std::string& venue_id) {
  std::vector<Activity*> result;
  for (auto& activity : activities) {
    if (activity->get_venue_id() == venue_id) {
      result.push_back(activity);
    }
  }
  return result;
}

// 时间段查询活动
std::vector<Activity*> Activity::query_activity_date(std::vector<Activity*>& activities, const std::string& activity_date) {
  std::vector<Activity*> result;
  for (const auto& activity : activities) {
    if (activity->get_activity_date() == activity_date) {
      result.push_back(activity);
    }
  }
  return result;
}




// 讲座类
// 构造函数
Lecture::Lecture(const std::string& input_activity_id, const std::string& input_activity_name, const std::string& input_organizer, int input_attendees, const std::string& input_start_time, const std::string& input_end_time, const std::string& input_activity_date, const std::string& input_speaker, const std::string& input_topic) : Activity(input_activity_id, input_activity_name, input_organizer, input_attendees, input_start_time, input_end_time, input_activity_date), speaker(input_speaker), topic(input_topic) {
}

// 覆盖获取活动性质
std::string Lecture::get_activity_type() const {
  return "讲座";
}

// 覆盖显示活动信息
void Lecture::display() const {
  Activity::display();
  std::cout << "主讲人:" << speaker << std::endl;
  std::cout << "讲座主题:" << topic << std::endl;
  std::cout << "活动性质:讲座" << std::endl;
}

// 覆盖检查场地需求
bool Lecture::check_venue(int capacity, const std::string& facilities) const {
  if (capacity < attendees) { // 检查容量
    return false;
  }
  // 检查是否有空调和电脑
  return facilities.find("空调") != std::string::npos && facilities.find("电脑") != std::string::npos;
}

// 覆盖保存到文件
void Lecture::save_file(std::ostream& out) const {
  out << activity_id << "|" << activity_name << "|" << organizer << "|" << speaker << "|" << attendees << "|" << start_time << "|"  << end_time << "|" << activity_date << "|" << topic;
}

// 覆盖从文件加载
void Lecture::load_file(std::istream& in) {
  std::string str;
  if (std::getline(in, str)) {
    std::stringstream ss(str);
    std::string token;

    // 跳过类型标识
    std::getline(ss, token, '|');
    
    // 依次读取
    std::getline(ss, token, '|');
    activity_id = token;
    std::getline(ss, token, '|');
    activity_name = token;
    std::getline(ss, token, '|');
    organizer = token;
    std::getline(ss, token, '|');
    attendees = std::stoi(token);
    std::getline(ss, token, '|');
    start_time = token;
    std::getline(ss, token, '|');
    end_time = token;
    std::getline(ss, token, '|');
    activity_date = token;
    std::getline(ss, token, '|');
    venue_id = token;
    std::getline(ss, token, '|');
    speaker = token;
    std::getline(ss, token, '|');
    topic = token;
  }
}

// 覆盖从字符串加载
void Lecture::load_string(std::stringstream& ss) {
  std::string token;

  // 依次读取
  std::getline(ss, token, '|');
  activity_id = token;
  std::getline(ss, token, '|');
  activity_name = token;
  std::getline(ss, token, '|');
  organizer = token;
  std::getline(ss, token, '|');
  speaker = token;
  std::getline(ss, token, '|');
  attendees = std::stoi(token);
  std::getline(ss, token, '|');
  start_time = token;
  std::getline(ss, token, '|');
  end_time = token;
  std::getline(ss, token, '|');
  activity_date = token;
  std::getline(ss, token, '|');
  topic = token;
  venue_id = "";  // 初始无场地
}

// 获取变量
std::string Lecture::get_speaker() const {
  return speaker;
}

std::string Lecture::get_topic() const {
  return topic;
}

// 设置变量
void Lecture::set_speaker(const std::string& input_speaker) {
  speaker = input_speaker;
}

void Lecture::set_topic(const std::string& input_topic) {
  topic = input_topic;
}




// 社团活动类
// 构造函数
Clubactivity::Clubactivity(const std::string& input_activity_id, const std::string& input_activity_name, const std::string& input_organizer, int input_attendees, const std::string& input_start_time, const std::string& input_end_time, const std::string& input_activity_date, const std::string& input_club_name, const std::string& input_act_type) : Activity(input_activity_id, input_activity_name, input_organizer, input_attendees, input_start_time, input_end_time, input_activity_date), club_name(input_club_name), act_type(input_act_type) {
}

// 覆盖获取活动性质
std::string Clubactivity::get_activity_type() const {
  return "社团活动";
}

// 覆盖显示活动信息
void Clubactivity::display() const {
  Activity::display();
  std::cout << "社团名称:" << club_name << std::endl;
  std::cout << "活动类型:" << act_type << std::endl;
  std::cout << "活动性质:社团活动" << std::endl;
}

// 覆盖检查场地需求
bool Clubactivity::check_venue(int capacity, const std::string& facilities) const {
  if (capacity < attendees) { // 检查容量
    return false;
  }
  // 检查是否有空调和电脑
  return facilities.find("空调") != std::string::npos && facilities.find("电脑") != std::string::npos;
}

// 覆盖保存到文件
void Clubactivity::save_file(std::ostream& out) const {
  out << activity_id << "|" << activity_name << "|" << organizer << "|" << club_name << "|" << attendees << "|" << start_time << "|"  << end_time << "|" << activity_date << "|" << act_type;
}

// 覆盖从文件加载
void Clubactivity::load_file(std::istream& in) {
  std::string line;
  if (std::getline(in, line)) {
    std::stringstream ss(line);
    std::string token;

    // 跳过类型标识
    std::getline(ss, token, '|');
    
    // 依次读取
    std::getline(ss, token, '|');
    activity_id = token;
    std::getline(ss, token, '|');
    activity_name = token;
    std::getline(ss, token, '|');
    organizer = token;
    std::getline(ss, token, '|');
    attendees = std::stoi(token);
    std::getline(ss, token, '|');
    start_time = token;
    std::getline(ss, token, '|');
    end_time = token;
    std::getline(ss, token, '|');
    activity_date = token;
    std::getline(ss, token, '|');
    venue_id = token;
    std::getline(ss, token, '|');
    club_name = token;
    std::getline(ss, token, '|');
    act_type = token;
  }
}

// 覆盖从字符串加载
void Clubactivity::load_string(std::stringstream& ss) {
  std::string token;

  // 依次读取
  std::getline(ss, token, '|');
  activity_id = token;
  std::getline(ss, token, '|');
  activity_name = token;
  std::getline(ss, token, '|');
  organizer = token;
  std::getline(ss, token, '|');
  club_name = token;
  std::getline(ss, token, '|');
  attendees = std::stoi(token);
  std::getline(ss, token, '|');
  start_time = token;
  std::getline(ss, token, '|');
  end_time = token;
  std::getline(ss, token, '|');
  activity_date = token;
  std::getline(ss, token, '|');
  act_type = token;
  venue_id = "";  // 初始无场地
}

// 获取变量
std::string Clubactivity::get_club_name() const {
  return club_name;
}

std::string Clubactivity::get_act_type() const {
  return act_type;
}

// 设置变量
void Clubactivity::set_club_name(const std::string& input_club_name) {
  club_name = input_club_name;
}

void Clubactivity::set_act_type(const std::string& input_act_type) {
  act_type = input_act_type;
}

// 体育比赛类
// 构造函数
Sportscompetition::Sportscompetition(const std::string& input_activity_id, const std::string& input_activity_name, const std::string& input_organizer, int input_attendees, const std::string& input_start_time, const std::string& input_end_time, const std::string& input_activity_date, const std::string& input_sport, const std::string& input_teams) : Activity(input_activity_id, input_activity_name, input_organizer, input_attendees, input_start_time, input_end_time, input_activity_date), sport(input_sport), teams(input_teams) {
}

// 覆盖获取活动性质
std::string Sportscompetition::get_activity_type() const {
  return "体育比赛";
}

// 覆盖显示活动信息
void Sportscompetition::display() const {
  Activity::display();
  std::cout << "比赛项目:" << sport << std::endl;
  std::cout << "参赛队伍:" << teams << std::endl;
  std::cout << "活动性质:体育比赛" << std::endl;
}

// 覆盖检查场地需求
bool Sportscompetition::check_venue(int capacity, const std::string& facilities) const {
  if (capacity < attendees) { // 检查容量
    return false;
  }
  // 无需检查空调和电脑
  return true;
}

// 覆盖保存到文件
void Sportscompetition::save_file(std::ostream& out) const {
  out << activity_id << "|" << activity_name << "|" << organizer << "|" << teams << "|" << attendees << "|" << start_time << "|"  << end_time << "|" << activity_date << "|" << sport;
}

// 覆盖从文件加载
void Sportscompetition::load_file(std::istream& in) {
  std::string line;
  if (std::getline(in, line)) {
    std::stringstream ss(line);
    std::string token;

    // 跳过类型标识
    std::getline(ss, token, '|');
    
    // 依次读取
    std::getline(ss, token, '|');
    activity_id = token;
    std::getline(ss, token, '|');
    activity_name = token;
    std::getline(ss, token, '|');
    organizer = token;
    std::getline(ss, token, '|');
    attendees = std::stoi(token);
    std::getline(ss, token, '|');
    start_time = token;
    std::getline(ss, token, '|');
    end_time = token;
    std::getline(ss, token, '|');
    activity_date = token;
    std::getline(ss, token, '|');
    venue_id = token;
    std::getline(ss, token, '|');
    sport = token;
    std::getline(ss, token, '|');
    teams = token;
  }
}

// 覆盖从字符串加载
void Sportscompetition::load_string(std::stringstream& ss) {
  std::string token;

  // 依次读取
  std::getline(ss, token, '|');
  activity_id = token;
  std::getline(ss, token, '|');
  activity_name = token;
  std::getline(ss, token, '|');
  organizer = token;
  std::getline(ss, token, '|');
  teams = token;
  std::getline(ss, token, '|');
  attendees = std::stoi(token);
  std::getline(ss, token, '|');
  start_time = token;
  std::getline(ss, token, '|');
  end_time = token;
  std::getline(ss, token, '|');
  activity_date = token;
  std::getline(ss, token, '|');
  sport = token;
  venue_id = "";  // 初始无场地
}

// 获取变量
std::string Sportscompetition::get_sport() const {
  return sport;
}

std::string Sportscompetition::get_teams() const {
  return teams;
}

// 设置变量
void Sportscompetition::set_sport(const std::string& input_sport) {
  sport = input_sport;
}

void Sportscompetition::set_teams(const std::string& input_teams) {
  teams = input_teams;
}





// 创建讲座
Activity* Activity::create_lecture(std::vector<Activity*>& activities) {
  std::cout << "\n--- 创建讲座 ---" << std::endl;
  
  std::string id = input_id("讲座", "L", activities);
  if (id.empty()) {
    std::cout << "已取消创建讲座" << std::endl;
    return nullptr;
  }
  
  std::string name = inputstring_must("请输入讲座名称:");
  if (name.empty()) {
    std::cout << "已取消创建讲座" << std::endl;
    return nullptr;
  }
  
  std::string organizer = inputstring_must("请输入主办方:");
  if (organizer.empty()) {
    std::cout << "已取消创建讲座" << std::endl;
    return nullptr;
  }
  
  std::string speaker = inputstring_must("请输入主讲人:");
  if (speaker.empty()) {
    std::cout << "已取消创建讲座" << std::endl;
    return nullptr;
  }
  
  std::string topic = inputstring_must("请输入讲座主题:");
  if (topic.empty()) {
    std::cout << "已取消创建讲座" << std::endl;
    return nullptr;
  }
  
  int attendees = inputint_positive("请输入预计人数:");
  if (attendees == -1) {
    std::cout << "已取消创建讲座" << std::endl;
    return nullptr;
  }
  
  std::string start_time, end_time;
  input_start_end(start_time, end_time);
  
  std::string activity_date = input_date("请输入活动日期(YYYY-MM-DD):");
  if (activity_date.empty()) {
    std::cout << "已取消创建讲座" << std::endl;
    return nullptr;
  }
  
  return new Lecture(id, name, organizer, attendees, start_time, end_time, activity_date, speaker, topic);
}

// 创建社团活动
Activity* Activity::create_clubactivity(std::vector<Activity*>& activities) {
  std::cout << "\n--- 创建社团活动 ---" << std::endl;
  
  std::string id = input_id("社团活动", "C", activities);
  if (id.empty()) {
    std::cout << "已取消创建社团活动" << std::endl;
    return nullptr;
  }
  
  std::string name = inputstring_must("请输入活动名称:");
  if (name.empty()) {
    std::cout << "已取消创建社团活动" << std::endl;
    return nullptr;
  }
  
  std::string organizer = inputstring_must("请输入主办方:");
  if (organizer.empty()) {
    std::cout << "已取消创建社团活动" << std::endl;
    return nullptr;
  }
  
  int attendees = inputint_positive("请输入预计人数:");
  if (attendees == -1) {
    std::cout << "已取消创建社团活动" << std::endl;
    return nullptr;
  }
  
  std::string start_time, end_time;
  input_start_end(start_time, end_time);
  
  std::string activity_date = input_date("请输入活动日期(YYYY-MM-DD):");
  if (activity_date.empty()) {
    std::cout << "已取消创建社团活动" << std::endl;
    return nullptr;
  }
  
  std::string club_name = inputstring_must("请输入社团名称:");
  if (club_name.empty()) {
    std::cout << "已取消创建社团活动" << std::endl;
    return nullptr;
  }
  
  std::string act_type = inputstring_must("请输入活动类型:");
  if (act_type.empty()) {
    std::cout << "已取消创建社团活动" << std::endl;
    return nullptr;
  }
  
  return new Clubactivity(id, name, organizer, attendees, start_time, end_time, activity_date, club_name, act_type);
}

// 创建体育比赛
Activity* Activity::create_sportscompetition(std::vector<Activity*>& activities) {
  std::cout << "\n--- 创建体育比赛 ---" << std::endl;
  
  std::string id = input_id("体育比赛", "S", activities);
  if (id.empty()) {
    std::cout << "已取消创建体育比赛" << std::endl;
    return nullptr;
  }
  
  std::string name = inputstring_must("请输入比赛名称:");
  if (name.empty()) {
    std::cout << "已取消创建体育比赛" << std::endl;
    return nullptr;
  }
  
  std::string organizer = inputstring_must("请输入主办方:");
  if (organizer.empty()) {
    std::cout << "已取消创建体育比赛" << std::endl;
    return nullptr;
  }
  
  int attendees = inputint_positive("请输入预计人数:");
  if (attendees == -1) {
    std::cout << "已取消创建体育比赛" << std::endl;
    return nullptr;
  }
  
  std::string start_time, end_time;
  input_start_end(start_time, end_time);
  
  std::string activity_date = input_date("请输入活动日期(YYYY-MM-DD):");
  if (activity_date.empty()) {
    std::cout << "已取消创建体育比赛" << std::endl;
    return nullptr;
  }
  
  std::string sport = inputstring_must("请输入比赛项目:");
  if (sport.empty()) {
    std::cout << "已取消创建体育比赛" << std::endl;
    return nullptr;
  }
  
  std::string teams = inputstring_must("请输入参赛队伍:");
  if (teams.empty()) {
    std::cout << "已取消创建体育比赛" << std::endl;
    return nullptr;
  }
  
  return new Sportscompetition(id, name, organizer, attendees, start_time, end_time, activity_date, sport, teams);
}