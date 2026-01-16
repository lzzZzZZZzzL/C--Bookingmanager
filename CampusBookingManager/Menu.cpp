#include "Menu.h"
#include <limits>
#include <algorithm>

// 静态变量
static std::vector<Activity*> activities; // 活动列表
static std::vector<Venue> venues; // 场地列表




// 静态函数
static int input_int(const std::string& prompt); // 输入整数
static std::string input_string(const std::string& prompt); // 输入字符串
static void activityManagement(); // 活动管理功能
static void venueManagement(); // 场地管理功能
static void bookingManagement(); // 预约管理功能
static void queryFunctions(); // 查询功能
static void dataManagement(); // 数据管理功能
static void loadBookingData(const std::string& filename); // 加载预约数据
static void menu(); // 主菜单
static void activity_menu(); // 活动管理菜单
static void venue_menu(); // 场地管理菜单
static void booking_menu(); // 预约管理菜单
static void query_menu(); // 查询功能菜单
static void manage_menu(); // 数据管理菜单





// 获取整数
int input_int(const std::string& prompt) {
  int value;
  while (true) {
    std::cout << prompt;
    std::cin >> value;
    if (std::cin.fail()) {
      std::cin.clear();
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      std::cout << "输入无效，请重新输入:";
    }
    else {
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      break;
    }
  }
  return value;
}

// 获取字符串
std::string input_string(const std::string& prompt) {
  std::string input;
  std::cout << prompt;
  std::getline(std::cin, input);
  return input;
}

// 活动管理功能
void activityManagement() {
  while (true) {
    system("cls"); // 清屏
    activity_menu();

    int choice = input_int("");

    switch (choice) {
    case 1: { // 1.创建讲座
      Activity* lecture = Activity::create_lecture(activities);
      if (lecture) {
        activities.push_back(lecture);
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 2: { // 2.创建社团活动
      Activity* clubActivity = Activity::create_clubactivity(activities);
      if (clubActivity) {
        activities.push_back(clubActivity);
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 3: { // 3.创建体育比赛
      Activity* sportsCompetition = Activity::create_sportscompetition(activities);
      if (sportsCompetition) {
        activities.push_back(sportsCompetition);
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 4: { // 4.查看所有活动
      std::cout << "\n--- 所有活动列表---" << std::endl;
      if (activities.empty()) {
        std::cout << "暂无活动记录" << std::endl;
      }
      else {
        std::vector<Activity*> sortedActivities = activities;

        // 排序
        std::sort(sortedActivities.begin(), sortedActivities.end(), [](const Activity* a, const Activity* b) {
            if (a->get_activity_date() != b->get_activity_date()) {
              return a->get_activity_date() < b->get_activity_date();
            }

            if (a->get_start_time() != b->get_start_time()) {
              return a->get_start_time() < b->get_start_time();
            }

            return a->get_end_time() < b->get_end_time();
          });

        for (size_t i = 0; i < sortedActivities.size(); ++i) {
          sortedActivities[i]->display();
          if (i < sortedActivities.size() - 1) {
            std::cout << std::endl;
          }
        }
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 5: { // 5.删除活动
      std::string activity_id = input_string("请输入要删除的活动编号:");
      Activity* activity = Activity::query_activity_id(activities, activity_id);
      if (activity) {
        
        activity->cancel_booking(venues);// 取消预约

        for (auto it = activities.begin(); it != activities.end(); ++it) {
          if (*it == activity) {
            activities.erase(it);
            delete activity;
            std::cout << "活动删除成功" << std::endl;
            break;
          }
        }
      }
      else {
        std::cout << "活动删除失败，活动编号不存在" << std::endl;
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 0: // 0.返回主菜单
      return;
    default:
      std::cout << "无效选择，请重新输入" << std::endl;
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
  }
}

// 场地管理功能
void venueManagement() {
  while (true) {
    system("cls"); // 清屏
    venue_menu();

    int choice = input_int("");

    switch (choice) {
    case 1: { // 1.添加场地
      Venue venue = Venue::createVenue(venues);
      if (venue.get_venue_id() != "") {
        venues.push_back(venue);
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 2: { // 2.查看所有场地
      std::cout << "\n--- 所有场地列表 ---" << std::endl;
      if (venues.empty()) {
        std::cout << "暂无场地记录" << std::endl;
      }
      else {
        for (size_t i = 0; i < venues.size(); ++i) {
          venues[i].display();
          if (i < venues.size() - 1) {
            std::cout << std::endl;
          }
        }
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 3: { // 3.删除场地
      std::string venue_id = input_string("请输入要删除的场地编号:");
      Venue* venue = Venue::findVenue(venues, venue_id);

      if (!venue) {
        std::cout << "场地删除失败，场地编号不存在" << std::endl;
        std::cout << "\n按回车键继续...";
        std::cin.get();
        break;
      }

      auto bookings = venue->get_bookings();
      if (!bookings.empty()) {
        std::cout << "无法删除场地，该场地还有预约记录" << std::endl;
        std::cout << "\n按回车键继续...";
        std::cin.get();
        break;
      }

      bool found = false;
      for (auto it = venues.begin(); it != venues.end(); ++it) {
        if (it->get_venue_id() == venue_id) {
          venues.erase(it);
          found = true;
          break;
        }
      }

      if (found) {
        std::cout << "场地删除成功" << std::endl;
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 4: { // 4.查看指定场地预约情况
      std::string venue_id = input_string("请输入场地编号:");
      Venue* venue = Venue::findVenue(venues, venue_id);
      if (venue) {
        venue->displayBookings();
      }
      else {
        std::cout << "场地不存在" << std::endl;
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 5: { // 5.查看所有场地预约情况
      std::cout << "\n--- 所有场地预约情况 ---" << std::endl;
      bool hasAnyBookings = false;
      for (const auto& venue : venues) {
        auto bookings = venue.get_bookings();
        if (!bookings.empty()) {
          hasAnyBookings = true;
          std::cout << "场地:" << venue.get_venue_id() << "-" << venue.get_venue_name() << std::endl;
          venue.displayBookings();
          std::cout << "------------------------------" << std::endl;
          std::cout << std::endl;
        }
      }
      if (!hasAnyBookings) {
        std::cout << "暂无预约记录" << std::endl;
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 0: // 0.返回主菜单
      return;
    default:
      std::cout << "无效选择，请重新输入" << std::endl;
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
  }
}

// 预约管理功能
void bookingManagement() {
  while (true) {
    system("cls"); // 清屏
    booking_menu();

    int choice = input_int("");

    switch (choice) {
    case 1: { // 1.创建预约
      std::cout << "\n--- 创建预约 ---" << std::endl;
      std::string activity_id = input_string("请输入活动编号:");
      std::string venue_id = input_string("请输入场地编号:");

      Activity* activity = Activity::query_activity_id(activities, activity_id);
      if (!activity) {
        std::cout << "活动不存在" << std::endl;
        std::cout << "\n按回车键继续...";
        std::cin.get();
        break;
      }

      if (activity->get_activity_date().empty()) {
        std::cout << "预约失败：活动没有设置日期" << std::endl;
        std::cout << "\n按回车键继续...";
        std::cin.get();
        break;
      }

      Venue* venue = Venue::findVenue(venues, venue_id);
      if (venue) {
        if (!activity->check_venue(venue->get_capacity(), venue->get_facilities())) {
          std::cout << "预约失败：该场地不符合活动要求" << std::endl;
          std::cout << "\n按回车键继续...";
          std::cin.get();
          break;
        }

        if (venue->addBooking(activity_id, activity->get_activity_name(), activity->get_organizer(), activity->get_attendees(), activity->get_activity_date(), activity->get_start_time(), activity->get_end_time())) {
          activity->set_venue_id(venue_id);
          std::cout << "预约成功,活动" << activity_id << "已预约场地" << venue_id
            << "，日期：" << activity->get_activity_date() << std::endl;
        }
      }
      else {
        std::cout << "场地不存在" << std::endl;
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 2: { // 2.取消预约
      std::string activity_id = input_string("请输入要取消预约的活动编号:");
      Activity* activity = Activity::query_activity_id(activities, activity_id);

      if (activity) {
        activity->cancel_booking(venues);
      }
      else {
        std::cout << "活动不存在" << std::endl;
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 3: { // 3.查看所有预约
      std::cout << "\n--- 所有预约记录---" << std::endl;

      std::vector<std::tuple<Activity*, std::string, std::string>> bookingList; // activity, date, time

      for (const auto& activity : activities) {
        if (activity->check_booked()) {
          Venue* venue = Venue::findVenue(venues, activity->get_venue_id());
          if (venue) {
            auto bookings = venue->get_bookings();
            for (const auto& booking : bookings) {
              if (booking.activity_id == activity->get_activity_id()) {
                bookingList.push_back(std::make_tuple(activity, booking.booking_date, booking.start_time));
                break;
              }
            }
          }
        }
      }

      std::sort(bookingList.begin(), bookingList.end(), [](const std::tuple<Activity*, std::string, std::string>& a, const std::tuple<Activity*, std::string, std::string>& b) {
            Activity* activityA = std::get<0>(a);
            std::string dateA = std::get<1>(a);
            std::string startTimeA = std::get<2>(a);

            Activity* activityB = std::get<0>(b);
            std::string dateB = std::get<1>(b);
            std::string startTimeB = std::get<2>(b);

            if (dateA != dateB) {
              return dateA < dateB;
            }

            if (startTimeA != startTimeB) {
              return startTimeA < startTimeB;
            }

            return activityA->get_end_time() < activityB->get_end_time();
        });

      if (bookingList.empty()) {
        std::cout << "暂无预约记录" << std::endl;
      }
      else {
        for (size_t i = 0; i < bookingList.size(); ++i) {
          if (i > 0) {
            std::cout << std::endl;
          }

          Activity* activity = std::get<0>(bookingList[i]);
          std::string date = std::get<1>(bookingList[i]);
          std::string start_time = std::get<2>(bookingList[i]);

          activity->display();

          Venue* venue = Venue::findVenue(venues, activity->get_venue_id());
          if (venue) {
            auto bookings = venue->get_bookings();
            for (const auto& booking : bookings) {
              if (booking.activity_id == activity->get_activity_id()) {
                std::cout << "预约日期:" << booking.booking_date << std::endl;
                std::cout << "预约时间:" << booking.booking_time << std::endl;
                break;
              }
            }
          }
        }
      }

      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 0: // 0.返回主菜单
      return;
    default:
      std::cout << "无效选择，请重新输入" << std::endl;
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
  }
}

// 查询功能
void queryFunctions() {
  while (true) {
    system("cls"); // 清屏
    query_menu();

    int choice = input_int("");

    switch (choice) {
    case 1: { // 1.按活动类型查询
      std::cout << "请选择活动类型:" << std::endl;
      std::cout << "1. 讲座" << std::endl;
      std::cout << "2. 社团活动" << std::endl;
      std::cout << "3. 体育比赛" << std::endl;
      std::cout << "请输入数字(1-3): ";

      int typeChoice;
      std::cin >> typeChoice;
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

      std::string act_type;
      switch (typeChoice) {
      case 1: act_type = "讲座"; break;
      case 2: act_type = "社团活动"; break;
      case 3: act_type = "体育比赛"; break;
      default:
        std::cout << "无效选择" << std::endl;
        std::cout << "\n按回车键继续...";
        std::cin.get();
        break;
      }

      if (!act_type.empty()) {
        auto results = Activity::query_activity_type(activities, act_type);

        std::cout << "\n--- 查询结果 ---" << std::endl;
        if (results.empty()) {
          std::cout << "没有找到相关活动" << std::endl;
        }
        else {
          for (const auto& activity : results) {
            activity->display();
            std::cout << "------------------------" << std::endl;
          }
        }
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 2: { // 2.按场地查询
      std::string venue_id = input_string("请输入场地编号:");
      auto results = Activity::query_activity_venue(activities, venue_id);

      std::cout << "\n--- 查询结果 ---" << std::endl;
      if (results.empty()) {
        std::cout << "该场地没有预约记录" << std::endl;
      }
      else {
        for (const auto& activity : results) {
          activity->display();
          std::cout << "------------------------" << std::endl;
        }
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 3: { // 3.按日期查询
      std::string queryDate = input_string("请输入查询日期(YYYY-MM-DD):");
      auto results = Activity::query_activity_date(activities, queryDate);
      std::cout << "\n--- 查询结果 ---" << std::endl;

      if (results.empty()) {
        std::cout << "该日期没有活动" << std::endl;
      }
      else {
        std::sort(results.begin(), results.end(),
          [](const Activity* a, const Activity* b) {
            return a->get_start_time() < b->get_start_time();
          });

        for (const auto& activity : results) {
          activity->display();
          std::cout << "------------------------" << std::endl;
        }
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 0: // 0.返回主菜单
      return;
    default:
      std::cout << "无效选择，请重新输入" << std::endl;
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
  }
}

// 数据管理功能
void dataManagement() {
  while (true) {
    system("cls"); // 清屏
    manage_menu();

    int choice = input_int("");

    switch (choice) {
    case 1: { // 1.保存数据到文件
      std::string activityFile = input_string("请输入活动文件名:");
      std::string venueFile = input_string("请输入场地文件名:");
      std::string bookingFile = input_string("请输入预约记录文件名:");

      Activity::save_total_activity(activities, activityFile);
      Venue::saveAllVenues(venues, venueFile);

      std::ofstream bookingOut(bookingFile);
      if (bookingOut.is_open()) {
        for (const auto& venue : venues) {
          auto bookings = venue.get_bookings();
          for (const auto& booking : bookings) {
            std::string timeRange = booking.start_time + "-" + booking.end_time;
            bookingOut << venue.get_venue_id() << "|" << booking.activity_id << "|" << booking.activity_name << "|"<< booking.organizer << "|" << booking.attendees << "|" << booking.booking_date << "|" << timeRange << std::endl;
          }
        }
        bookingOut.close();
        std::cout << "成功保存预约记录数据到文件" << bookingFile << std::endl;
      }
      else {
        std::cout << "无法创建预约记录文件" << std::endl;
      }

      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 2: { // 2.加载文件数据覆盖系统
      std::string activityFile = input_string("请输入活动文件名:");
      std::string venueFile = input_string("请输入场地文件名:");
      std::string bookingFile = input_string("请输入预约文件名:");

      // 清空现有数据
      Activity::delete_activity(activities);
      venues.clear();

      // 加载数据
      activities = Activity::load_total_activity(activityFile);
      venues = Venue::loadAllVenues(venueFile);
      if (!bookingFile.empty()) {
        loadBookingData(bookingFile);
      }

      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 3: { // 3.清空所有数据
      std::cout << "确认要清空所有数据吗？(1为是):";
      char confirm;
      std::cin >> confirm;
      std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
      if (confirm == '1') {
        Activity::delete_activity(activities);
        venues.clear();
        std::cout << "所有数据已清空" << std::endl;
      }
      else {
        std::cout << "操作已取消" << std::endl;
      }
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 4: { // 4.系统信息
      std::cout << "\n--------- 系统信息 ---------" << std::endl;
      std::cout << "活动总数:" << activities.size() << std::endl;
      std::cout << "场地总数:" << venues.size() << std::endl;

      int bookingCount = 0;
      for (const auto& activity : activities) {
        if (activity->check_booked()) {
          bookingCount++;
        }
      }
      std::cout << "预约总数:" << bookingCount << std::endl;
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
    case 0: // 0.返回主菜单
      return;
    default:
      std::cout << "无效选择，请重新输入" << std::endl;
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
  }
}

// 加载预约数据
void loadBookingData(const std::string& filename) {
  std::ifstream inFile(filename);
  if (!inFile.is_open()) {
    std::cout << "无法打开预约文件:" << filename << std::endl;
    return;
  }

  std::string line;
  int successCount = 0;
  int failCount = 0;

  while (std::getline(inFile, line)) {
    std::stringstream ss(line);
    std::string venue_id, activity_id, activity_name, organizer, attendeesStr, booking_date, booking_time;

    if (std::getline(ss, venue_id, '|') && std::getline(ss, activity_id, '|') && std::getline(ss, activity_name, '|') && std::getline(ss, organizer, '|') && std::getline(ss, attendeesStr, '|') && std::getline(ss, booking_date, '|') && std::getline(ss, booking_time, '|')) {

      Venue* venue = Venue::findVenue(venues, venue_id);
      Activity* activity = Activity::query_activity_id(activities, activity_id);

      if (venue && activity) {
        int attendees = std::stoi(attendeesStr);

        // 解析时间
        std::string start_time, end_time;
        size_t dashPos = booking_time.find('-');
        if (dashPos != std::string::npos) {
          start_time = booking_time.substr(0, dashPos);
          end_time = booking_time.substr(dashPos + 1);

          // 添加预约
          if (venue->addBooking(activity_id, activity_name, organizer, attendees,
            booking_date, start_time, end_time)) {
            activity->set_venue_id(venue_id);
            successCount++;
          }
          else {
            failCount++;
          }
        }
        else {
          failCount++;
        }
    }
    else {
      failCount++;
    }
    }
  }

  inFile.close();
  std::cout << "成功加载" << successCount << "个预约" << std::endl;
}

// 主菜单
void menu() {
  std::cout << "\n------------------------------------" << std::endl;
  std::cout << "    校园活动与场地智能预约平台" << std::endl;
  std::cout << "------------------------------------" << std::endl;
  std::cout << "1.活动管理" << std::endl;
  std::cout << "2.场地管理" << std::endl;
  std::cout << "3.预约管理" << std::endl;
  std::cout << "4.查询功能" << std::endl;
  std::cout << "5.数据管理" << std::endl;
  std::cout << "0.退出系统" << std::endl;
  std::cout << "------------------------------------" << std::endl;
  std::cout << "请选择操作:";
}

// 活动管理菜单
void activity_menu() {
  std::cout << "\n---------- 活动管理 ----------" << std::endl;
  std::cout << "1.创建讲座" << std::endl;
  std::cout << "2.创建社团活动" << std::endl;
  std::cout << "3.创建体育比赛" << std::endl;
  std::cout << "4.查看所有活动" << std::endl;
  std::cout << "5.删除活动" << std::endl;
  std::cout << "0.返回主菜单" << std::endl;
  std::cout << "------------------------------" << std::endl;
  std::cout << "请选择操作:";
}

// 场地管理菜单
void venue_menu() {
  std::cout << "\n---------- 场地管理 ----------" << std::endl;
  std::cout << "1.添加场地" << std::endl;
  std::cout << "2.查看所有场地" << std::endl;
  std::cout << "3.删除场地" << std::endl;
  std::cout << "4.查看指定场地预约情况" << std::endl;
  std::cout << "5.查看所有场地预约情况" << std::endl;
  std::cout << "0.返回主菜单" << std::endl;
  std::cout << "------------------------------" << std::endl;
  std::cout << "请选择操作:";
}

// 预约管理菜单
void booking_menu() {
  std::cout << "\n---------- 预约管理 ----------" << std::endl;
  std::cout << "1.创建预约" << std::endl;
  std::cout << "2.取消预约" << std::endl;
  std::cout << "3.查看所有预约" << std::endl;
  std::cout << "0.返回主菜单" << std::endl;
  std::cout << "------------------------------" << std::endl;
  std::cout << "请选择操作:";
}

// 查询功能菜单
void query_menu() {
  std::cout << "\n---------- 查询功能 ----------" << std::endl;
  std::cout << "1.按活动类型查询" << std::endl;
  std::cout << "2.按场地查询" << std::endl;
  std::cout << "3.按日期查询" << std::endl;
  std::cout << "0.返回主菜单" << std::endl;
  std::cout << "------------------------------" << std::endl;
  std::cout << "请选择操作:";
}

// 数据管理菜单
void manage_menu() {
  std::cout << "\n---------- 数据管理 ----------" << std::endl;
  std::cout << "1.保存数据到文件" << std::endl;
  std::cout << "2.加载文件数据覆盖系统" << std::endl;
  std::cout << "3.清空所有数据" << std::endl;
  std::cout << "4.系统信息" << std::endl;
  std::cout << "0.返回主菜单" << std::endl;
  std::cout << "------------------------------" << std::endl;
  std::cout << "请选择操作:";
}





// 菜单接口
void api_main_menu() {
  while (true) {
    system("cls"); // 清屏
    menu();

    int choice = input_int("");

    switch (choice) {
    case 1:
      activityManagement();
      break;
    case 2:
      venueManagement();
      break;
    case 3:
      bookingManagement();
      break;
    case 4:
      queryFunctions();
      break;
    case 5:
      dataManagement();
      break;
    case 0:
      Activity::delete_activity(activities);
      venues.clear();
      return;
    default:
      std::cout << "无效选择，请重新输入" << std::endl;
      std::cout << "\n按回车键继续...";
      std::cin.get();
      break;
    }
  }
}