#include <string_view>
#include <vector>
#include <sstream>
#include <utility>

using std::string;
using std::string_view;
using std::vector;

vector<Person> LoadPersons(string_view db_name,
                           int db_connection_timeout,
                           bool db_allow_exceptions,
                           DBLogLevel db_log_level,
                           int min_age,
                           int max_age,
                           string_view name_filter) {
    if (min_age > max_age) {
        std::swap(min_age, max_age);
    }

    DBHandler db = [&] {
        DBConnector connector(db_allow_exceptions, db_log_level);
        if (db_name.rfind("tmp."sv, 0) == 0) {           
            return connector.ConnectTmp(db_name, db_connection_timeout);
        }
        return connector.Connect(db_name, db_connection_timeout);
    }();

    if (!db_allow_exceptions && !db.IsOK()) {
        return {};
    }

    std::ostringstream query_str;
    query_str << "from Persons "
              << "select Name, Age "
              << "where Age between " << min_age << " and " << max_age;

    if (!name_filter.empty()) {
        query_str << " and Name like '%" << db.Quote(name_filter) << "%'";
    }

    DBQuery query(query_str.str());

    vector<Person> persons;
    for (auto&& [name, age] : db.LoadRows<string, int>(query)) {
        persons.emplace_back(std::move(name), age);
    }
    return persons;
}
