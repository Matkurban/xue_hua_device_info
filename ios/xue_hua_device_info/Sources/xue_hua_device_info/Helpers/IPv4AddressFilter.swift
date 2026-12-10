import Foundation

enum IPv4AddressFilter {
    static func isUnusable(_ ip: String) -> Bool {
        if ip.isEmpty { return true }
        if ip.hasPrefix("127.") { return true }
        if ip.hasPrefix("169.254.") { return true }
        let parts = ip.split(separator: ".").compactMap { Int($0) }
        if parts.count == 4, parts[0] == 198, (parts[1] == 18 || parts[1] == 19) {
            return true
        }
        return false
    }
}
