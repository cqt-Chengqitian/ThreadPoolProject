#include <iostream>
#include <chrono>
#include <thread>
#include "threadpool.h"
using namespace std;

using uLong = unsigned long long;

class MyTask : public Task
{
public:
    MyTask(int begin, int end)
        : m_begin(begin)
        , m_end(end)
    {}

    Any run()  // run方法最终就在线程池分配的线程中去执行
    {
        std::cout << "thread id: " << std::this_thread::get_id() << "  start" << std::endl;

        std::this_thread::sleep_for(std::chrono::seconds(3));
        uLong sum = 0;
        for (uLong i = m_begin; i <= m_end; i++) sum += i;

        std::cout << "thread id: " << std::this_thread::get_id() << "  end" << std::endl;
        return sum;
    }

private:
    int m_begin;
    int m_end;
};

int main()
{
    {
        ThreadPool pool;
        pool.setMode(PoolMode::MODE_CACHED);
        // 开始启动线程池
        pool.start(3);

        // linux上，这些Result对象也是局部对象，要析构的！！！
        Result res1 = pool.submitTask(std::make_shared<MyTask>(1, 100000000));
        Result res2 = pool.submitTask(std::make_shared<MyTask>(100000001, 200000000));
        Result res3 = pool.submitTask(std::make_shared<MyTask>(200000001, 300000000));
        pool.submitTask(std::make_shared<MyTask>(100000001, 200000000));
        pool.submitTask(std::make_shared<MyTask>(100000001, 200000000));
        pool.submitTask(std::make_shared<MyTask>(100000001, 200000000));
        pool.submitTask(std::make_shared<MyTask>(100000001, 200000000));
        pool.submitTask(std::make_shared<MyTask>(100000001, 200000000));
        pool.submitTask(std::make_shared<MyTask>(100000001, 200000000));

        uLong sum1 = res1.get().cast_<uLong>();
        uLong sum2 = res2.get().cast_<uLong>();
        uLong sum3 = res3.get().cast_<uLong>();

        cout << "------>    rusult : " << (sum1 + sum2 + sum3) << "   <------" << endl;
    } // 这里Result对象会进行析构，释放资源
    
    cout << "------    get out   ------" << endl;

    getchar();
}