#ifndef VENUE_H
#define VENUE_H

#include <string>
#include <vector>
#include <map>

// 预约记录结构体
struct BookingRecord {
  std::string activity_id; // 活动编号
  std::string activity_name; // 活动名称
  std::string organizer; // 主办方
  int attendees; // 人数
  std::string booking_date; // 预约日期
  std::string booking_time; // 预约时间
  std::string start_time; // 开始时间
  std::string end_time; // 结束时间

  // 重载<排序
  bool operator<(const BookingRecord& other) const;

  // 检查时间冲突
  bool hasTimeConflict(const std::string& start, const std::string& end) const;
};

// 场地类
class Venue {
private:
  std::string venue_id; // 场地编号
  std::string venue_name; // 场地名称
  int capacity; // 容量
  std::string facilities; // 配套设施
  std::vector<BookingRecord> bookings; // 预约时间表

public:
  // 构造函数
  Venue(const std::string& input_venue_id = "", const std::string& input_venue_name = "", int input_capacity = 0, const std::string& input_facilities = "");
  Venue(const Venue& other);

  // 获取变量
  std::string get_venue_id() const;
  std::string get_venue_name() const;
  int get_capacity() const;
  std::string get_facilities() const;
  std::vector<BookingRecord> get_bookings() const;

  // 设置变量
  void set_venue_id(const std::string& input_venue_id);
  void set_venue_name(const std::string& input_venue_name);
  void set_capacity(int input_capacity);
  void set_facilities(const std::string& input_facilities);

    
  // 添加预约
  bool addBooking(const std::string& activity_id, const std::string& activity_name, const std::string& organizer, int attendees, const std::string& booking_date, const std::string& start_time, const std::string& end_time);
  bool addBooking(const BookingRecord& booking);

  // 取消预约
  bool cancel_booking(const std::string& activity_id);

  // 检查时间冲突
  bool hasTimeConflict(const std::string& booking_date, const std::string& start_time, const std::string& end_time) const;

  // 获取指定时间段的预约
  std::vector<BookingRecord> getBookingsByTime(const std::string& start_time, const std::string& end_time) const;

  // 获取指定活动的预约
  BookingRecord* getBookingByActivity(const std::string& activity_id);

  // 显示场地信息
  void display() const;

  // 显示预约时间表
  void displayBookings() const;

  // 清空所有预约
  void clearBookings();

  // 保存到文件
  void save_file(std::ostream& out) const;

  // 从文件加载
  void load_file(std::istream& in);

  // 排序预约记录
  void sortBookings();

  // 加载场地文件
  static std::vector<Venue> loadAllVenues(const std::string& filename);

  // 保存场地文件
  static bool saveAllVenues(const std::vector<Venue>& venues, const std::string& filename);

  // 查找场地
  static Venue* findVenue(std::vector<Venue>& venues, const std::string& venue_id);

  // 创建场地
  static Venue createVenue(std::vector<Venue>& venues);
};

#endif