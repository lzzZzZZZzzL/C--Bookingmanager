#ifndef ACTIVITY_H
#define ACTIVITY_H

#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>

// 活动类
class Activity {
protected:
  std::string activity_id; // 活动编号
  std::string activity_name; // 活动名称
  std::string organizer; // 主办方
  int attendees; // 预计人数
  std::string start_time; // 开始时间
  std::string end_time; // 结束时间
  std::string activity_date; // 活动日期
  std::string venue_id; // 预约场地ID

public:
  // 构造函数
  Activity(const std::string& input_activity_id = "", const std::string& input_activity_name = "", const std::string& input_organizer = "", int input_attendees = 0, const std::string& input_start_time = "", const std::string& input_end_time = "", const std::string& input_activity_date = "");

  // 析构函数
  virtual ~Activity() {}

  // 获取变量
  std::string get_activity_id() const;
  std::string get_activity_name() const;
  std::string get_organizer() const;
  int get_attendees() const;
  std::string get_start_time() const;
  std::string get_end_time() const;
  std::string get_activity_date() const;
  std::string get_venue_id() const;

  // 设置变量
  void set_activity_id(const std::string& input_activity_id);
  void set_activity_name(const std::string& activity_name);
  void set_organizer(const std::string& input_organizer);
  void set_attendees(int input_attendees);
  void set_start_time(const std::string& input_start_time);
  void set_end_time(const std::string& input_end_time);
  void set_activity_date(const std::string& input_activity_date);
  void set_venue_id(const std::string& input_venue_id);

  // 获取活动性质
  virtual std::string get_activity_type() const = 0;

  // 显示活动信息
  virtual void display() const;

  // 检查场地需求
  virtual bool check_venue(int capacity, const std::string& facilities) const = 0;

  // 保存到文件
  virtual void save_file(std::ostream& out) const;

  // 从文件加载
  virtual void load_file(std::istream& in);
  
  // 从字符串加载
  virtual void load_string(std::stringstream& ss);

  // 预约场地
  bool book_venue(std::vector<class Venue>& venues, const std::string& venue_id);

  // 取消预约
  bool cancel_booking(std::vector<Venue>& venues);

  // 检查是否预约
  bool check_booked() const;

  // 加载活动文件
  static std::vector<Activity*> load_total_activity(const std::string& filename);

  // 保存活动文件
  static bool save_total_activity(const std::vector<Activity*>& activities, const std::string& filename);

  // 编号查找活动
  static Activity* query_activity_id(std::vector<Activity*>& activities, const std::string& activity_id);

  // 删除活动
  static void delete_activity(std::vector<Activity*>& activities);

  // 类型查找活动
  static std::vector<Activity*> query_activity_type(std::vector<Activity*>& activities, const std::string& act_type);

  // 场地查找活动
  static std::vector<Activity*> query_activity_venue(std::vector<Activity*>& activities, const std::string& venue_id);

  // 时间查询活动
  static std::vector<Activity*> query_activity_date(std::vector<Activity*>& activities, const std::string& activity_date);

  // 创建讲座
  static Activity* create_lecture(std::vector<Activity*>& activities);

  // 创建社团活动
  static Activity* create_clubactivity(std::vector<Activity*>& activities);

  // 创建体育比赛
  static Activity* create_sportscompetition(std::vector<Activity*>& activities);


};



// 讲座类
class Lecture : public Activity {
private:
  std::string speaker; // 主讲人
  std::string topic; // 讲座主题

public:
  // 构造函数
  Lecture(const std::string& input_activity_id = "", const std::string& input_activity_name = "", const std::string& input_organizer = "", int input_attendees = 0, const std::string& input_start_time = "", const std::string& input_end_time = "", const std::string& input_activity_date = "", const std::string& input_speaker = "", const std::string& input_topic = "");

  // 覆盖获取活动性质
  std::string get_activity_type() const override;

  // 覆盖显示活动信息
  void display() const override;

  // 覆盖检查场地需求
  bool check_venue(int capacity, const std::string& facilities) const override;

  // 覆盖保存到文件
  void save_file(std::ostream& out) const override;

  // 覆盖从文件加载
  void load_file(std::istream& in) override;

  // 覆盖从字符串加载
  void load_string(std::stringstream& ss) override;

  // 获取变量
  std::string get_speaker() const;
  std::string get_topic() const;

  // 设置变量
  void set_speaker(const std::string& input_speaker);
  void set_topic(const std::string& input_topic);
};



// 社团活动类
class Clubactivity : public Activity {
private:
  std::string club_name; // 社团名称
  std::string act_type; // 活动类型

public:
  // 构造函数
  Clubactivity(const std::string& input_activity_id = "", const std::string& input_activity_name = "", const std::string& input_organizer = "", int input_attendees = 0, const std::string& input_start_time = "", const std::string& input_end_time = "", const std::string& input_activity_date = "", const std::string& input_club_name = "", const std::string& input_act_type = "");

  // 覆盖获取活动性质
  std::string get_activity_type() const override;

  // 覆盖显示活动信息
  void display() const override;

  // 覆盖检查场地需求
  bool check_venue(int capacity, const std::string& facilities) const override;

  // 覆盖保存到文件
  void save_file(std::ostream& out) const override;

  // 覆盖从文件加载
  void load_file(std::istream& in) override;

  // 覆盖从字符串加载
  void load_string(std::stringstream& ss) override;

  // 获取变量
  std::string get_club_name() const;
  std::string get_act_type() const;

  // 设置变量
  void set_club_name(const std::string& input_club_name);
  void set_act_type(const std::string& input_act_type);
};



// 体育比赛类
class Sportscompetition : public Activity {
private:
  std::string sport; // 比赛项目
  std::string teams; // 参赛队伍

public:
  // 构造函数
  Sportscompetition(const std::string& input_activity_id = "", const std::string& input_activity_name = "", const std::string& input_organizer = "", int input_attendees = 0, const std::string& input_start_time = "", const std::string& input_end_time = "", const std::string& input_activity_date = "", const std::string& input_sport = "", const std::string& input_teams = "");

  // 覆盖获取活动性质
  std::string get_activity_type() const override;

  // 覆盖显示活动信息
  void display() const override;

  // 覆盖检查场地需求
  bool check_venue(int capacity, const std::string& facilities) const override;

  // 覆盖保存到文件
  void save_file(std::ostream& out) const override;

  // 覆盖从文件加载
  void load_file(std::istream& in) override;

  // 覆盖从字符串加载
  void load_string(std::stringstream& ss) override;

  // 获取变量
  std::string get_sport() const;
  std::string get_teams() const;

  // 设置变量
  void set_sport(const std::string& input_sport);
  void set_teams(const std::string& input_teams);
};

#endif