#include "monitor.h"
#include <stdio.h>

#define MIB (1024.0 * 1024.0)

#if defined(PLATFORM_WEB)
#include <emscripten/heap.h>

static void printMemory(void)
{
    printf(" | Wasm capacity %.2f MiB", emscripten_get_heap_size()/MIB);
}
#elif defined(__APPLE__)
#include <CoreFoundation/CFNumber.h>
#include <IOKit/IOKitLib.h>
#include <mach/mach.h>

// These optional driver counters describe the entire device.
static double counter(CFTypeRef stats, CFStringRef name)
{
    if (!stats || CFGetTypeID(stats) != CFDictionaryGetTypeID()) return -1;
    CFNumberRef value = CFDictionaryGetValue(stats, name);
    double n;
    if (value && CFGetTypeID(value) == CFNumberGetTypeID() &&
        CFNumberGetValue(value, kCFNumberDoubleType, &n)) return n;
    return -1;
}

static void printMemory(void)
{
    mach_task_basic_info_data_t info;
    mach_msg_type_number_t count = MACH_TASK_BASIC_INFO_COUNT;
    if (task_info(mach_task_self(), MACH_TASK_BASIC_INFO, (task_info_t)&info, &count) == KERN_SUCCESS)
        printf(" | PLAY RSS %.1f MiB", info.resident_size/MIB);
    else printf(" | PLAY RSS n/a");

    CFTypeRef stats = NULL;
    io_service_t gpu = IOServiceGetMatchingService(0, IOServiceMatching("IOAccelerator"));
    if (gpu) {
        stats = IORegistryEntryCreateCFProperty(gpu, CFSTR("PerformanceStatistics"), NULL, 0);
        IOObjectRelease(gpu);
    }
    double load = counter(stats, CFSTR("Device Utilization %"));
    double memory = counter(stats, CFSTR("In use system memory"));
    if (stats) CFRelease(stats);

    printf(" | GPU (system) ");
    if (load >= 0) printf("%.0f%%", load);
    else printf("n/a");
    printf(" | GPU shared memory (system) ");
    if (memory >= 0) printf("%.1f MiB", memory/MIB);
    else printf("n/a");
}
#else
static void printMemory(void) {}
#endif

void monitorFrame(double now)
{
    static double start = -1;
    static int frames;
    if (start < 0) {
        start = now;
        return;
    }
    frames++;
    double elapsed = now - start;
    if (elapsed < 1.0) return;
    printf("[PLAY] %.1f FPS | %.2f ms/frame", frames/elapsed, 1000*elapsed/frames);
    printMemory();
    putchar('\n');
    fflush(stdout);
    frames = 0;
    start = now;
}
