void ParseCitySubjson(std::vector<City>& cities, const Json& cities_json, const Country& country) {
    const auto& city_list = cities_json.AsList();
    cities.reserve(cities.size() + city_list.size());

    for (const auto& city_json : city_list) {
        const auto& obj = city_json.AsObject();

        std::string name      = obj.at("name"s).AsString();
        std::string iso_code  = obj.at("iso_code"s).AsString();
        std::string phone     = obj.at("phone_code"s).AsString();

        cities.emplace_back(City{
            std::move(name),
            std::move(iso_code),
            country.phone_code + phone,
            country.name,
            country.iso_code,
            country.time_zone,
            country.languages
        });
    }
}

void ParseCountryJson(std::vector<Country>& countries, std::vector<City>& cities, const Json& json) {
    const auto& countries_list = json.AsList();
    countries.reserve(countries.size() + countries_list.size());

    for (const auto& country_json : countries_list) {
        const auto& obj = country_json.AsObject();

        Country country{
            obj.at("name"s).AsString(),
            obj.at("iso_code"s).AsString(),
            obj.at("phone_code"s).AsString(),
            obj.at("time_zone"s).AsString(),
            {} 
        };

        const auto& langs = obj.at("languages"s).AsList();
        country.languages.reserve(langs.size());
        for (const auto& lang_obj : langs) {
            country.languages.push_back(FromString<Language>(lang_obj.AsString()));
        }

        countries.push_back(std::move(country));
        Country& saved_country = countries.back();

        const Json& cities_json = obj.at("cities"s);

        ParseCitySubjson(cities, cities_json, saved_country);
    }
}
