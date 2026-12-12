/* Run in the disposable Kubuntu development guest with the Vulkan headers,
 * binutils and the libc and Vulkan runtime for i386 installed.
 *
 * gcc -m32 -std=c11 -Wall -Wextra -Werror -ffreestanding -fno-pie \
 *     -fno-stack-protector -c tools/smoke-vulkan-i386.c -o /tmp/fluffy-vulkan-i386.o
 * ld -m elf_i386 -dynamic-linker /lib/ld-linux.so.2 -o /tmp/fluffy-vulkan-i386 \
 *     /tmp/fluffy-vulkan-i386.o /usr/lib/i386-linux-gnu/libc.so.6 \
 *     /usr/lib/i386-linux-gnu/libvulkan.so.1
 * VK_DRIVER_FILES=/usr/share/vulkan/icd.d/lvp_icd.json /tmp/fluffy-vulkan-i386
 */

#include <vulkan/vulkan.h>

extern int printf(const char *, ...);
extern void exit(int) __attribute__((noreturn));

static void check(const char *operation, VkResult value)
{
    if (value != VK_SUCCESS) {
        printf("%s failed: %d\n", operation, value);
        exit(1);
    }
}

/* The kernel enters here directly, without a C caller's return address. */
__attribute__((force_align_arg_pointer)) void _start(void)
{
    VkInstance instance;
    const VkInstanceCreateInfo instance_info = { .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO };
    check("vkCreateInstance", vkCreateInstance(&instance_info, 0, &instance));

    uint32_t device_count = 0;
    check("Count devices", vkEnumeratePhysicalDevices(instance, &device_count, 0));
    if (!device_count) {
        printf("Vulkan reported no devices\n");
        exit(1);
    }
    VkPhysicalDevice physical_devices[device_count];
    check("Read devices", vkEnumeratePhysicalDevices(instance, &device_count, physical_devices));
    VkPhysicalDevice physical_device = physical_devices[0];
    VkPhysicalDeviceProperties properties;
    vkGetPhysicalDeviceProperties(physical_device, &properties);

    uint32_t family_count = 0;
    vkGetPhysicalDeviceQueueFamilyProperties(physical_device, &family_count, 0);
    if (!family_count) {
        printf("Vulkan reported no queue families\n");
        exit(1);
    }
    VkQueueFamilyProperties families[family_count];
    vkGetPhysicalDeviceQueueFamilyProperties(physical_device, &family_count, families);
    uint32_t graphics_queue = 0;
    while (graphics_queue < family_count && !(families[graphics_queue].queueFlags & VK_QUEUE_GRAPHICS_BIT)) {
        ++graphics_queue;
    }
    if (graphics_queue == family_count) {
        printf("Vulkan reported no graphics queue\n");
        exit(1);
    }

    const float priority = 1.0f;
    const VkDeviceQueueCreateInfo queue_info = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO,
        .queueFamilyIndex = graphics_queue,
        .queueCount = 1,
        .pQueuePriorities = &priority
    };
    const VkDeviceCreateInfo device_info = {
        .sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO,
        .queueCreateInfoCount = 1,
        .pQueueCreateInfos = &queue_info
    };
    VkDevice device;
    check("vkCreateDevice", vkCreateDevice(physical_device, &device_info, 0, &device));
    VkQueue queue;
    vkGetDeviceQueue(device, graphics_queue, 0, &queue);

    const VkFenceCreateInfo fence_info = { .sType = VK_STRUCTURE_TYPE_FENCE_CREATE_INFO };
    VkFence fence;
    check("vkCreateFence", vkCreateFence(device, &fence_info, 0, &fence));
    const VkSubmitInfo submit = { .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO };
    check("vkQueueSubmit", vkQueueSubmit(queue, 1, &submit, fence));
    check("Wait for queue fence", vkWaitForFences(device, 1, &fence, VK_TRUE, 5000000000ULL));
    vkDestroyFence(device, fence, 0);
    vkDestroyDevice(device, 0);
    vkDestroyInstance(instance, 0);

    printf("ELF process pointer width: %u bits\n", (unsigned int)sizeof(void *) * 8);
    printf("Vulkan device: %s\n", properties.deviceName);
    printf("Vulkan API: %u.%u.%u\n", VK_API_VERSION_MAJOR(properties.apiVersion),
           VK_API_VERSION_MINOR(properties.apiVersion), VK_API_VERSION_PATCH(properties.apiVersion));
    printf("Graphics queue submission and fence completed\n");
    exit(0);
}
