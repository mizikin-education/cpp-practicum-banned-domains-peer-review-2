#include <algorithm>
#include <iostream>
#include <string>
#include <sstream>
#include <string_view>
#include <vector>

using namespace std;

/*
    Разработайте класс Domain, задающий домен. Этот класс должен:
        *   позволять конструирование из объекта string;
        *   определять operator==;
        *   иметь метод IsSubdomain, принимающий другой домен и возвращающий bool, если this его поддомен.
*/
class Domain final
{
public:
    Domain(std::string domain)
        : domain_(std::move(domain))
    {}

    bool operator ==(const Domain& other_domain) const
    {
        return domain_ == other_domain.domain_;
    }

    bool IsSubdomain(const Domain& other_domain) const
    {
        const size_t other_domain_size = other_domain.domain_.size();
        if (other_domain.domain_.size() >= domain_.size())
        {
            return false;
        }

        // https://en.cppreference.com/w/cpp/algorithm/equal
        if (!std::equal(other_domain.domain_.rbegin(),
            other_domain.domain_.rend(),
            domain_.rbegin())) // Проверяем, что домен и поддомен имеют одинаковые суффиксы, (проверяем префиксы => reverse_iterator)
        {
            return false;
        }

        if (*(domain_.rbegin() + other_domain_size) != '.') // Проверяем, что после суффикса поддомен имеет символ '.'
        {
            return false;
        }

        return true;
    }

    const std::string& GetDomain() const
    {
        return domain_;
    }

private:
    std::string domain_;
};

/*
    Разработайте класс DomainChecker со следующими методами:
        *   Конструктор. Принимает запрещённые домены. Конструктор должен принимать список доменов через пару итераторов.
        *   Метод bool IsForbidden, принимающий домен и возвращающий true в случае, если он запрещён.
*/
class DomainChecker final
{
public:
    template <typename InputIt>
    DomainChecker(InputIt begin, InputIt end)
        : forbidden_domains(begin, end)
    {
        std::sort(forbidden_domains.begin(), forbidden_domains.end(), domain_less_);

        auto It = std::unique(forbidden_domains.begin(), forbidden_domains.end(),
            [](const Domain& lhs, const Domain& rhs)
            {
                return rhs.IsSubdomain(lhs);
            });

        forbidden_domains.erase(It, forbidden_domains.end());
    }

    bool IsForbidden(const Domain& domain)
    {
        if (forbidden_domains.empty())
        {
            return false;
        }

        // https://en.cppreference.com/w/cpp/algorithm/upper_bound
        if (auto it = std::upper_bound(forbidden_domains.begin(), forbidden_domains.end(), domain, domain_less_); // Эта функция вернёт итератор на элемент, больший искомого
            it != forbidden_domains.begin()) // Если он вернул не begin, то префикс найден
        {
            const auto& domain_ref = *(it - 1); // Равный или меньший домен

            if (domain_ref == domain || domain.IsSubdomain(domain_ref))
            {
                return true;
            }
        }
        return false;
    }

private:
    std::vector<Domain> forbidden_domains;

    struct
    {
        bool operator()(const Domain& lhs, const Domain& rhs) const
        {
            return std::lexicographical_compare(lhs.GetDomain().rbegin(), lhs.GetDomain().rend(), rhs.GetDomain().rbegin(), rhs.GetDomain().rend());
        }
    } domain_less_;

};

template <typename Number>
std::vector<Domain> ReadDomains(istream& input, const Number num)
{
    std::vector<Domain> result;
    result.reserve(num);

    std::string domain;
    for (size_t i = 0; i < num; ++i)
    {
        std::getline(input, domain);
        result.push_back(domain);
    }

    return result;
}

template <typename Number>
Number ReadNumberOnLine(istream& input)
{
    string line;
    getline(input, line);

    Number num{};
    std::istringstream(line) >> num;

    return num;
}

int main()
{
    const std::vector<Domain> forbidden_domains = ReadDomains(cin, ReadNumberOnLine<size_t>(cin));
    DomainChecker checker(forbidden_domains.begin(), forbidden_domains.end());

    const std::vector<Domain> test_domains = ReadDomains(cin, ReadNumberOnLine<size_t>(cin));
    for (const Domain& domain : test_domains)
    {
        cout << (checker.IsForbidden(domain) ? "Bad"sv : "Good"sv) << endl;
    }
}