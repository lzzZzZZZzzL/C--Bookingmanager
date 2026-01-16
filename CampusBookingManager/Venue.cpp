#include "Venue.h"
#include <algorithm>
#include <sstream>
#include <iostream>
#include <fstream>
#include <iomanip>
#include <limits>

// BookingRecord重载<运算符
bool BookingRecord::operator<(const BookingRecord& other) const {
  // 按日期排序
  if (booking_date != other.booking_date) {
    return booking_date < other.booking_date;
  }
  
  return start_time < other.start_time; // 按时间排序
}

// 检查时间冲突
bool BookingRecord::hasTimeConflict(const std::string& start, const std::string& end) const {
  int start_hour = std::stoi(start.substr(0, 2));
  int start_min = std::stoi(start.substr(3, 2));
  int startTotal = start_hour * 60 + start_min;
  
  int end_hour = std::stoi(end.substr(0, 2));
  int end_min = std::stoi(end.substr(3, 2));
  int endTotal = end_hour * 60 + end_min;
  
  int existingStartHour = std::stoi(start_time.substr(0, 2));
  int existingStartMin = std::stoi(start_time.substr(3, 2));
  int existingStartTotal = existingStartHour * 60 + existingStartMin;
  
  int existingEndHour = std::stoi(end_time.substr(0, 2));
  int existingEndMin = std::stoi(end_time.substr(3, 2));
  int existingEndTotal = existingEndHour * 60 + existingEndMin;
  
  return (startTotal < existingEndTotal && endTotal > existingStartTotal);
}

// Venue类实现
// 构造函数
Venue::Venue(const std::string& input_venue_id, const std::string& input_venue_name, int input_capacity, const std::string& input_facilities) : venue_id(input_venue_id), venue_name(input_venue_name), capacity(input_capacity), facilities(input_facilities) {
}

// 构造函数
Venue::Venue(const Venue& other) : venue_id(other.venue_id), venue_name(other.venue_name), capacity(other.capacity), facilities(other.facilities), bookings(other.bookings) {
}

// 获取变量
std::string Venue::get_venue_id() const {
  return venue_id;
}

std::string Venue::get_venue_name() const {
  return venue_name;
}

int Venue::get_capacity() const {
  return capacity;
}

std::string Venue::get_facilities() const {
  return facilities;
}

std::vector<BookingRecord> Venue::get_bookings() const {
  return bookings;
}

// 设置变量
void Venue::set_venue_id(const std::string& input_venue_id) {
  venue_id = input_venue_id;
}

void Venue::set_venue_name(const std::string& input_venue_name) {
  venue_name = input_venue_name;
}

void Venue::set_capacity(int input_capacity) {
  capacity = input_capacity;
}

void Venue::set_facilities(const std::string& input_facilities) {
  facilities = input_facilities;
}

/// 添加预约
bool Venue::addBooking(const std::string& activity_id, const std::string& activity_name, const std::string& organizer, int attendees, const std::string& booking_date, const std::string& start_time, const std::string& end_time) {
  // 检查容量
  if (attendees > capacity) {
    std::cout << "预约失败：参与人数" << attendees << "超过场地容量" << capacity << std::endl;
    return false;
  }

  // 检查时间
  if (hasTimeConflict(booking_date, start_time, end_time)) {
    std::cout << "预约失败：时间段冲突，场地已被预约" << std::endl;
    return false;
  }

  // 创建预约记录
  BookingRecord booking;
  booking.activity_id = activity_id;
  booking.activity_name = activity_name;
  booking.organizer = organizer;
  booking.attendees = attendees;
  booking.start_time = start_time;
  booking.end_time = end_time;
  booking.booking_date = booking_date;
  booking.booking_time = start_time + "-" + end_time;

  bookings.push_back(booking);
  sortBookings();
  return true;
}

// 添加预约
bool Venue::addBooking(const BookingRecord& booking) {
  // 检查容量
  if (booking.attendees > capacity) {
    std::cout << "预约失败：参与人数" << booking.attendees << "超过场地容量" << capacity << std::endl;
    return false;
  }

  // 检查时间
  if (hasTimeConflict(booking.booking_date, booking.start_time, booking.end_time)) {
    std::cout << "预约失败：时间段冲突，场地已被预约" << std::endl;
    return false;
  }

  bookings.push_back(booking);
  sortBookings();
  return true;
}

// 取消预约
bool Venue::cancel_booking(const std::string& activity_id) {
  for (auto it = bookings.begin(); it != bookings.end(); ++it) {
    if (it->activity_id == activity_id) {
      bookings.erase(it);
      return true;
    }
  }
  return false;
}

// 检查时间冲突
bool Venue::hasTimeConflict(const std::string& booking_date, const std::string& start_time, const std::string& end_time) const {
  for (const auto& booking : bookings) {
    if (booking.booking_date == booking_date) {

      if (booking.hasTimeConflict(start_time, end_time)) {
        return true;
      }
    }
  }
  return false;
}

// 获取指定时间段的预约
std::vector<BookingRecord> Venue::getBookingsByTime(const std::string& start_time, const std::string& end_time) const {
  std::vector<BookingRecord> result;
  for (const auto& booking : bookings) {
    if (booking.start_time >= start_time && booking.end_time <= end_time) {
      result.push_back(booking);
    }
  }
  return result;
}

// 获取指定活动的预约
BookingRecord* Venue::getBookingByActivity(const std::string& activity_id) {
  for (auto& booking : bookings) {
    if (booking.activity_id == activity_id) {
      return &booking;
    }
  }
  return nullptr;
}

// 显示场地信息
void Venue::display() const {
  std::cout << "场地编号:" << venue_id << std::endl;
  std::cout << "场地名称:" << venue_name << std::endl;
  std::cout << "容量:" << capacity << "人" << std::endl;
  std::cout << "配套设施:" << facilities << std::endl;
  std::cout << "当前预约数量:" << bookings.size() << std::endl;
}

// 显示预约时间表
void Venue::displayBookings() const {
  std::cout << "\n--- " << venue_name << " 预约时间表 ---" << std::endl;
  if (bookings.empty()) {
    std::cout << "暂无预约记录" << std::endl;
    return;
  }

  std::cout << std::left << std::setw(8) << "活动编号" << "  "  << std::setw(12) << "活动名称" << "  " << std::setw(4) << "人数" << "  " << std::setw(10) << "预约日期" << "  " << std::setw(11) << "预约时间" << "  " << "主办方" << std::endl;
  std::cout << std::string(60, '-') << std::endl;

  for (const auto& booking : bookings) {
    std::cout << std::left << std::setw(8) << booking.activity_id << "  " << std::setw(12) << (booking.activity_name.length() > 12 ? booking.activity_name.substr(0, 9) + "..." : booking.activity_name) << "  " << std::setw(4) << booking.attendees << "  " << std::setw(10) << booking.booking_date << "  " << std::setw(11) << booking.booking_time << "  " << booking.organizer << std::endl;
  }
  std::cout << std::endl;
}

// 清空所有预约
void Venue::clearBookings() {
  bookings.clear();
}

// 保存到文件
void Venue::save_file(std::ostream& out) const {
  int computer, airconditioner;
  if (facilities.find("电脑") != std::string::npos) {
    computer = 1;
  }
  else {
    computer = 0;
  }

  if (facilities.find("空调") != std::string::npos) {
    airconditioner = 1;
  }
  else {
    airconditioner = 0;
  }
  
  out << venue_id << "|" << venue_name << "|" << capacity << "|" << "|"  << computer << "|" << airconditioner;
}

// 从文件加载
void Venue::load_file(std::istream& in) {
  std::string line;
  if (std::getline(in, line)) {
    std::stringstream ss(line);
    std::string token;

    std::getline(ss, token, '|');
    venue_id = token;
    std::getline(ss, token, '|');
    venue_name = token;
    std::getline(ss, token, '|');
    capacity = std::stoi(token);
    std::getline(ss, token, '|');
    facilities = token;
  }

  // 读取预约记录
  if (std::getline(in, line)) {
    if (line.find("BOOKINGS:") == 0) {
      int bookingCount = 0;
      bookingCount = std::stoi(line.substr(9));
      bookings.clear();

      for (int i = 0; i < bookingCount; ++i) {
        if (std::getline(in, line)) {
          std::stringstream ss(line);
          BookingRecord booking;
          std::string token;

          std::getline(ss, token, '|');
          booking.activity_id = token;
          std::getline(ss, token, '|');
          booking.activity_name = token;
          std::getline(ss, token, '|');
          booking.organizer = token;
          std::getline(ss, token, '|');
          booking.attendees = std::stoi(token);
          std::getline(ss, token, '|');
          booking.booking_date = token;
          std::getline(ss, token, '|');
          booking.booking_time = token;
          std::getline(ss, token, '|');
          booking.start_time = token;
          std::getline(ss, token, '|');
          booking.end_time = token;

          bookings.push_back(booking);
        }
      }
    }
  }
}

// 排序预约记录
void Venue::sortBookings() {
  std::sort(bookings.begin(), bookings.end());
}

// 加载场地文件
std::vector<Venue> Venue::loadAllVenues(const std::string& filename) {
  std::vector<Venue> venues;
  std::ifstream inFile(filename);

  if (!inFile.is_open()) {
    std::cout << "无法打开场地文件:" << filename << std::endl;
    return venues;
  }

  std::string line;
  while (std::getline(inFile, line)) {
    std::stringstream ss(line);
    std::string venue_id, venue_name, facilities, token;
    int capacity;

    if (std::getline(ss, venue_id, '|') &&
      std::getline(ss, venue_name, '|') &&
      std::getline(ss, token, '|')) {
      capacity = std::stoi(token);
      
      
      std::string computer, airConditioner;
      std::getline(ss, computer, '|');
      std::getline(ss, airConditioner, '|');
      
      // 根据选项生成设施
      if (computer == "1" && airConditioner == "1") {
        facilities = "电脑 空调";
      } else if (computer == "1") {
        facilities = "电脑";
      } else if (airConditioner == "1") {
        facilities = "空调";
      } else {
        facilities = "无特殊设施";
      }
      

      Venue venue(venue_id, venue_name, capacity, facilities);
      venues.push_back(venue);
    }
  }

  inFile.close();
  std::cout << "成功加载" << venues.size() << "个场地" << std::endl;
  return venues;
}

// 保存场地文件
bool Venue::saveAllVenues(const std::vector<Venue>& venues, const std::string& filename) {
  std::ofstream outFile(filename);

  if (!outFile.is_open()) {
    std::cout << "无法创建场地文件" << filename << std::endl;
    return false;
  }

  for (const auto& venue : venues) {
    int computer, airconditioner;
    if (venue.get_facilities().find("电脑") != std::string::npos) {
      computer = 1;
    }
    else {
      computer = 0;
    }

    if (venue.get_facilities().find("空调") != std::string::npos) {
      airconditioner = 1;
    }
    else {
      airconditioner = 0;
    }

    outFile << venue.get_venue_id() << "|" << venue.get_venue_name() << "|" << venue.get_capacity() << "|" << computer << "|" << airconditioner << std::endl;
  }

  outFile.close();
  std::cout << "成功保存场地数据到文件" << filename << std::endl;
  return true;
}

// 查找场地
Venue* Venue::findVenue(std::vector<Venue>& venues, const std::string& venue_id) {
  for (auto& venue : venues) {
    if (venue.get_venue_id() == venue_id) {
      return &venue;
    }
  }
  return nullptr;
}

// 创建场地
Venue Venue::createVenue(std::vector<Venue>& venues) {
  std::cout << "\n--- 添加场地 ---" << std::endl;
  
  std::string id;
  while (true) {
    id = []() -> std::string {
      std::string input;
      std::cout << "请输入场地编号:";
      std::getline(std::cin, input);
      return input;
    }();
    
    if (id.empty()) {
      std::cout << "已取消添加场地" << std::endl;
      return Venue();
    }
    
    if (Venue::findVenue(venues, id)) {
      std::cout << "场地编号已存在,请重新输入" << std::endl;
      continue;
    }
    
    break;
  }
  
  std::string name;
  while (true) {
    std::cout << "请输入场地名称:";
    std::getline(std::cin, name);
    
    if (name.empty()) {
      std::cout << "已取消添加场地" << std::endl;
      return Venue();
    }
    break;
  }
  
  int capacity;
  while (true) {
    std::cout << "请输入场地容量:";
    if (!(std::cin >> capacity) || capacity <= 0) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "请输入大于0的正整数" << std::endl;
      continue;
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    break;
  }
  
  std::cout << "请选择配套设施:" << std::endl;
  std::cout << "1. 电脑 (1为是):";
  char hasComputer;
  std::cin >> hasComputer;
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  
  std::cout << "2. 空调 (1为是):";
  char hasAirConditioner;
  std::cin >> hasAirConditioner;
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
  
  std::string facilities = "";
  if (hasComputer == '1') {
    facilities += "电脑 ";
  }
  if (hasAirConditioner == '1') {
    facilities += "空调 ";
  }
  if (facilities.empty()) {
    facilities = "无特殊设施";
  }
  
  std::cout << "场地添加成功" << std::endl;
  return Venue(id, name, capacity, facilities);
}