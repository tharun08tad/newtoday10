#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <queue>
#include <vector>
#include <atomic>
#include <chrono>

using namespace std;

queue<int> buffer;
mutex mtx;
condition_variable cv;

atomic<int> producedCount(0);
atomic<bool> finished(false);

// Producer function taking user-provided items and delay
void producer(const vector<int>& items, int delayMs)
{
    for (int item : items)
    {
        this_thread::sleep_for(
            chrono::milliseconds(delayMs));

        {
            lock_guard<mutex> lock(mtx);

            buffer.push(item);
            producedCount++;

            cout << "Produced: " << item << endl;
        }

        cv.notify_one();
    }

    {
        lock_guard<mutex> lock(mtx);
        finished = true;
    }
    cv.notify_all();
}

// Consumer function
void consumer()
{
    while (true)
    {
        unique_lock<mutex> lock(mtx);

        cv.wait(lock, []
        {
            return !buffer.empty() || finished;
        });

        if (buffer.empty() && finished)
            break;

        int item = buffer.front();
        buffer.pop();

        lock.unlock();

        cout << "Consumed: " << item << endl;
    }
}

int main()
{
    int maxItems, delayMs;

    cout << "Enter number of items to produce: ";
    cin >> maxItems;

    cout << "Enter production delay in milliseconds (e.g., 100): ";
    cin >> delayMs;

    vector<int> items(maxItems);
    cout << "Enter " << maxItems << " integer values: ";
    for (int i = 0; i < maxItems; i++)
    {
        cin >> items[i];
    }

    cout << "\nProducer-Consumer System Started\n"
         << endl;

    thread producerThread(producer, cref(items), delayMs);
    thread consumerThread(consumer);

    producerThread.join();
    consumerThread.join();

    cout << "\nTotal Items Produced: "
         << producedCount << endl;

    cout << "Producer-Consumer System Completed"
         << endl;

    return 0;
}