#include <iostream>
#include <thread>
#include <semaphore>
#include <mutex>
#include <vector>

const int N = 20;
int arr[N]{};
std::counting_semaphore<2> sem(2);
std::mutex flag;

void writeToArray(int threadNum)
{
	while (true)
	{
		sem.acquire();
		int index = -1;
		{
			std::lock_guard<std::mutex> lock(flag);
			for (int i = 0; i < N; ++i)
			{
				if (arr[i] == 0)
				{
					arr[i] = threadNum;
					index = i;
					break;
				}
			}
		}
		sem.release();
		if (index == -1)
		{
			break;
		}
		{
			std::lock_guard<std::mutex> lock(flag);
			std::cout << "Thread " << threadNum << " wrote to index " << index << std::endl;
		}
	}
}

int main()
{
	std::vector<std::thread> threads;
	for (int i = 0; i < 5; i++)
	{
		threads.emplace_back(writeToArray, i);
	}
	for (auto& thread : threads)
	{
		thread.join();
	}

	std::cout << "Final array: ";
	for (int i = 0; i < N; i++)
	{
		std::cout << arr[i] << " ";
	}
	std::cout << std::endl;
	return 0;
}