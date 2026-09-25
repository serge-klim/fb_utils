#include "cpu_info.hpp"
#include <cstdint>

#include <utility>
#include <span>
#include <format>

namespace {

std::uint64_t read_midr() noexcept {
   std::uint64_t midr = 0;
   // SYS_MIDR_EL0 (main ID register); explicit encoding because not all
   // assemblers accept the midr_el0 alias in inline asm.
   asm volatile ("mrs %0, S3_0_C0_C0_0" : "=r" (midr));
   return midr;
}

constexpr char const* implementer_name(std::uint8_t impl) noexcept {
   switch (impl) {
      case 0x41: return "ARM";
      case 0x42: return "Broadcom";
      case 0x43: return "Cavium";
      case 0x44: return "AMD";
      case 0x48: return "HiSilicon";
      case 0x4D: return "Apple";
      case 0x4E: return "NXP";
      case 0x50: return "APM";
      case 0x51: return "Authenics";
      case 0x53: return "Samsung";
      case 0x56: return "Marvell";
      case 0x5F: return "NVIDIA";
      case 0x61: return "Ampere";
      case 0xC0: return "FAE";
      default:   return "Unknown";
   }
}

// Known AArch64 core part numbers; anything else is reported as raw hex.
constexpr char const* part_name(std::uint16_t part) noexcept {
   switch (part) {
      case 0xD08: return "Cortex-A72";
      case 0xD09: return "Cortex-A73";
      case 0xD0A: return "Cortex-A75";
      case 0xD0B: return "Cortex-A55";
      case 0xD0C: return "Neoverse-N1";
      case 0xD0D: return "Cortex-A76";
      case 0xD0E: return "Cortex-A76AE";
      case 0xD0F: return "Cortex-A77";
      case 0xD41: return "Cortex-A78";
      case 0xD49: return "Neoverse-N2";
      case 0xD4D: return "Cortex-X1";
      case 0xD4F: return "Neoverse-V1";
      default:    return nullptr;
   }
}

} // namespace

std::string utils::v1::cpu_id_string() {
   auto midr = read_midr();
   auto const impl = static_cast<std::uint8_t>((midr >> 24) & 0xff);
   auto const part = static_cast<std::uint16_t>((midr >> 4) & 0xfff);
   auto const rev  = static_cast<std::uint8_t>(midr & 0xf);
   auto res = std::string{implementer_name(impl)};
   res += ' ';
   if (auto const name = part_name(part)) {
      res += name;
      res += ' ';
   }
   return res + std::format("(impl={:#06x} part={:#06x} rev={:#06x})", int(impl), int(part), int(rev));
}
