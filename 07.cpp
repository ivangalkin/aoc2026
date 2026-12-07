#include "template.h"
#include <string.h>

using namespace std;

#define ASSERT_EQ(a, b)                                                        \
  do {                                                                         \
    auto _a = (a);                                                             \
    auto _b = (b);                                                             \
    if (_a != _b) {                                                            \
      std::cout << _a << " != " << _b << std::endl;                            \
      assert(0);                                                               \
    }                                                                          \
  } while (0)

#define myprint(arg)                                                           \
  do {                                                                         \
    std::cout << "" #arg << " = " << arg << std::endl;                         \
  } while (0)

using ll = int64_t;

struct Point {
  ll x, y;
  auto operator<=>(const Point &) const = default;
  Point operator+(Point o) const { return {x + o.x, y + o.y}; }
};

namespace std {
template <> struct hash<Point> {
  size_t operator()(Point p) const noexcept {
    return hash<ll>{}(p.x) ^ (hash<ll>{}(p.y) << 1);
  }
};
} // namespace std

constexpr std::array<Point, 4> DIRS4{{{0, 1}, {1, 0}, {0, -1}, {-1, 0}}};

namespace {

enum LocationType { IS, FROM, BETWEEN, MY_RULE_ON_THE_OTHER_END };

struct Location {
  std::string_view id;
  LocationType type;
  ll x;
  ll y;
  std::string_view first;
  std::string_view second;

  constexpr Location(std::string_view id_, LocationType type_, ll x_, ll y_,
                     std::string_view first_, std::string_view second_)
      : id(id_), type(type_), x(x_), y(y_), first(first_), second(second_) {
    if (type == BETWEEN && (first > second)) {
      std::swap(first, second);
    }
  }

  bool operator==(const Location &other) const = default;
  auto operator<=>(const Location &other) const = default;
};

constexpr Location input_real[]{{"NTQC", FROM, +18, -8, "GNMWQN", ""},
                                {"FSJPM", FROM, +120, -69, "FF", ""},
                                {"CGJ", BETWEEN, 0, 0, "KPSC", "WRCDN"},
                                {"QFQ", FROM, +88, +251, "TG", ""},
                                {"TQ", FROM, +42, +279, "KWGC", ""},
                                {"RTK", BETWEEN, 0, 0, "MSPPRQ", "BVSPCM"},
                                {"DBB", FROM, -213, +196, "KPVD", ""},
                                {"VQFST", FROM, +226, -170, "NSGQNF", ""},
                                {"QTSSHR", BETWEEN, 0, 0, "FJWNB", "WQBHP"},
                                {"TK", FROM, -15, +315, "NJC", ""},
                                {"BG", IS, 16936, 17634, "", ""},
                                {"NCQKW", BETWEEN, 0, 0, "NS", "JRBV"},
                                {"T", BETWEEN, 0, 0, "FDB", "BCJNPV"},
                                {"MGRVNC", FROM, +182, +266, "BF", ""},
                                {"NMV", BETWEEN, 0, 0, "BQGB", "KPTPQV"},
                                {"RKPF", FROM, +242, -37, "HRBP", ""},
                                {"VSVSQ", BETWEEN, 0, 0, "DQ", "VF"},
                                {"VRMNS", FROM, -235, +130, "FS", ""},
                                {"WGR", FROM, -337, -74, "CV", ""},
                                {"JBM", BETWEEN, 0, 0, "HQRWP", "WKVS"},
                                {"BP", FROM, +52, +145, "SG", ""},
                                {"HRV", FROM, -146, +20, "KQQP", ""},
                                {"HVGN", BETWEEN, 0, 0, "BMH", "MPNFP"},
                                {"NQTMR", FROM, -43, -75, "TQQGP", ""},
                                {"RMNHJK", IS, 16646, 17244, "", ""},
                                {"RGG", FROM, -68, +373, "RHWSR", ""},
                                {"KSRBWT", FROM, +75, +199, "NTMS", ""},
                                {"RKHT", BETWEEN, 0, 0, "RNGP", "BC"},
                                {"GRVPD", FROM, -178, -229, "MFJ", ""},
                                {"NG", BETWEEN, 0, 0, "WGMCS", "MRQ"},
                                {"BVJKK", BETWEEN, 0, 0, "GRFKHW", "WJFC"},
                                {"NMVSSV", FROM, +183, +136, "KF", ""},
                                {"BHMD", FROM, -90, -56, "NNHHPT", ""},
                                {"KGQS", BETWEEN, 0, 0, "NM", "JD"},
                                {"FDSQK", BETWEEN, 0, 0, "SBGVD", "JBN"},
                                {"SHQWFW", FROM, +107, -72, "GWSGPJ", ""},
                                {"VPKJ", FROM, -273, -204, "SKQP", ""},
                                {"V", IS, 16984, 17162, "", ""},
                                {"N", BETWEEN, 0, 0, "BSBSV", "BCSF"},
                                {"SMFMHK", BETWEEN, 0, 0, "MRN", "SGVJGG"},
                                {"SNSFMD", BETWEEN, 0, 0, "PNTBB", "PGKJHW"},
                                {"GSN", FROM, -231, -38, "DKWP", ""},
                                {"QBSDG", BETWEEN, 0, 0, "TQQGP", "QWPPGW"},
                                {"CSRSQH", BETWEEN, 0, 0, "RMRVD", "BPM"},
                                {"HVC", BETWEEN, 0, 0, "STRPB", "WVNTH"},
                                {"GRFKHW", BETWEEN, 0, 0, "SWBM", "WQVSJ"},
                                {"HVJKMD", BETWEEN, 0, 0, "DBVJ", "DVM"},
                                {"PMTFSN", FROM, -26, -65, "GMMPT", ""},
                                {"QNVFB", FROM, +389, -23, "HBS", ""},
                                {"RDJ", BETWEEN, 0, 0, "BWNCS", "MSPKSK"},
                                {"QRPB", IS, 17394, 17022, "", ""},
                                {"HWQC", IS, 17362, 14818, "", ""},
                                {"RC", BETWEEN, 0, 0, "PDKJ", "JQPJR"},
                                {"RKSN", BETWEEN, 0, 0, "FGH", "PWNS"},
                                {"DJK", BETWEEN, 0, 0, "NHFC", "CNSJGB"},
                                {"BQRVDM", FROM, +351, -266, "WHH", ""},
                                {"RMS", FROM, +11, +212, "DJQR", ""},
                                {"NWKPTB", FROM, -72, -114, "JWPG", ""},
                                {"CVGN", IS, 17345, 15303, "", ""},
                                {"WGS", BETWEEN, 0, 0, "RWRMVG", "CCKS"},
                                {"SMDVS", BETWEEN, 0, 0, "T", "MG"},
                                {"GMJS", BETWEEN, 0, 0, "NH", "RWRMVG"},
                                {"SKWQPN", IS, 17923, 15766, "", ""},
                                {"GTTM", FROM, -253, +0, "DFBKMB", ""},
                                {"GTWH", BETWEEN, 0, 0, "WB", "CKW"},
                                {"NMV", BETWEEN, 0, 0, "MTDQN", "BQGB"},
                                {"MRN", IS, 18028, 15310, "", ""},
                                {"VMVMNP", BETWEEN, 0, 0, "SJCD", "WFB"},
                                {"SHOVEL", FROM, +116, +11, "HVGN", ""},
                                {"MPNFP", FROM, -89, -176, "CFTSJG", ""},
                                {"JVHQS", BETWEEN, 0, 0, "MFQV", "WPTQS"},
                                {"VQTRC", BETWEEN, 0, 0, "FQJWMS", "JGKV"},
                                {"FS", BETWEEN, 0, 0, "DBJV", "GSNJC"},
                                {"DCB", BETWEEN, 0, 0, "JG", "JBKFK"},
                                {"DDFF", IS, 17839, 15911, "", ""},
                                {"CNJM", FROM, +148, +61, "N", ""},
                                {"BCJNPV", IS, 16615, 16659, "", ""},
                                {"W", FROM, +112, +150, "RDJ", ""},
                                {"MJSM", BETWEEN, 0, 0, "WKKRPM", "BRPJC"},
                                {"ST", IS, 16453, 13960, "", ""},
                                {"WCFCD", BETWEEN, 0, 0, "HFDJBM", "MSTH"},
                                {"KMRM", BETWEEN, 0, 0, "TGQQKH", "JBKFK"},
                                {"NBSQQS", FROM, +152, +93, "HRFN", ""},
                                {"BCQM", BETWEEN, 0, 0, "CTGCNP", "DVHT"},
                                {"WJ", BETWEEN, 0, 0, "HQQFW", "JNS"},
                                {"QKKKN", BETWEEN, 0, 0, "TPN", "DV"},
                                {"VQTRC", FROM, -60, -19, "BMFR", ""},
                                {"CGJJ", FROM, +42, -187, "QR", ""},
                                {"VQFST", FROM, +226, -170, "DVPPQ", ""},
                                {"CHTWQV", IS, 16228, 14175, "", ""},
                                {"HMMQ", BETWEEN, 0, 0, "TJFNDN", "TRGVNN"},
                                {"GDJJ", FROM, -134, +80, "SNTF", ""},
                                {"VJJC", BETWEEN, 0, 0, "TF", "DHW"},
                                {"MR", IS, 17005, 16448, "", ""},
                                {"VDN", BETWEEN, 0, 0, "NTRH", "FFCSSR"},
                                {"KWV", BETWEEN, 0, 0, "CQQFV", "MQNMD"},
                                {"PGTF", BETWEEN, 0, 0, "QKKNN", "FCVK"},
                                {"BMRMB", FROM, -212, +127, "QW", ""},
                                {"HQRWP", BETWEEN, 0, 0, "HQK", "GMVPNK"},
                                {"RGJJQQ", BETWEEN, 0, 0, "VHV", "HS"},
                                {"GN", BETWEEN, 0, 0, "TRMS", "QWFD"},
                                {"NWJNG", FROM, +103, -111, "SDQWDJ", ""},
                                {"RDWPGQ", BETWEEN, 0, 0, "TC", "DQKF"},
                                {"JG", BETWEEN, 0, 0, "VW", "HKJF"},
                                {"CR", FROM, +83, +267, "HF", ""},
                                {"DJQR", BETWEEN, 0, 0, "GCDM", "PKVJQN"},
                                {"TB", BETWEEN, 0, 0, "RSJRQS", "HMS"},
                                {"CNK", BETWEEN, 0, 0, "PSBPHB", "SKQP"},
                                {"SHRPF", BETWEEN, 0, 0, "SK", "TDW"},
                                {"GQM", BETWEEN, 0, 0, "GHFVPM", "HFBCB"},
                                {"KMRPCH", BETWEEN, 0, 0, "PW", "NQ"},
                                {"NRDS", FROM, +6, -61, "DNNRFF", ""},
                                {"QTSW", IS, 16685, 15352, "", ""},
                                {"FQTJQ", FROM, +231, +177, "VBSS", ""},
                                {"GPJF", FROM, +121, +58, "RB", ""},
                                {"CWCBQ", FROM, -288, -74, "PPMDF", ""},
                                {"KGCBPD", BETWEEN, 0, 0, "VQTRC", "RVDVV"},
                                {"CMF", BETWEEN, 0, 0, "SKJTD", "WWFNHW"},
                                {"RNRSFD", FROM, -21, +111, "NWMR", ""},
                                {"MT", BETWEEN, 0, 0, "SNTF", "BJRG"},
                                {"HRFN", FROM, -279, -32, "WNPWHW", ""},
                                {"SCRD", BETWEEN, 0, 0, "SCK", "GFPFB"},
                                {"NSGQNF", FROM, +188, -82, "JBCF", ""},
                                {"VWHG", BETWEEN, 0, 0, "GRKCTB", "QWDTR"},
                                {"BQRVDM", BETWEEN, 0, 0, "VTMWGF", "NVDWQ"},
                                {"HRBP", IS, 16993, 16337, "", ""},
                                {"TJWVN", FROM, -307, -151, "GSNJC", ""},
                                {"SJWPN", BETWEEN, 0, 0, "GWCT", "GQ"},
                                {"RMRKH", FROM, -82, +181, "JVDVCS", ""},
                                {"MW", BETWEEN, 0, 0, "S", "HNB"},
                                {"FCVK", IS, 17366, 16229, "", ""},
                                {"HPRQ", BETWEEN, 0, 0, "THJNCM", "TDPRWQ"},
                                {"PTG", BETWEEN, 0, 0, "JSJCJJ", "PC"},
                                {"CNK", FROM, +190, -65, "KDT", ""},
                                {"GW", BETWEEN, 0, 0, "WKVS", "SMH"},
                                {"KFKS", FROM, -58, -78, "J", ""},
                                {"FRFSWD", FROM, +71, -18, "HR", ""},
                                {"C", BETWEEN, 0, 0, "RQPK", "NHP"},
                                {"D", IS, 17045, 16916, "", ""},
                                {"NSBJJN", FROM, +40, +169, "GGSJ", ""},
                                {"SJWPN", BETWEEN, 0, 0, "KMRPCH", "GWCT"},
                                {"NRDS", FROM, +6, -61, "VBSS", ""},
                                {"JRPQ", FROM, +107, -72, "GWSGPJ", ""},
                                {"NG", FROM, -51, +44, "NTCJM", ""},
                                {"FJ", FROM, +171, -244, "TPN", ""},
                                {"BBMN", BETWEEN, 0, 0, "CRPC", "VRGFD"},
                                {"JSVVN", IS, 17140, 15319, "", ""},
                                {"VVMKV", IS, 16608, 16728, "", ""},
                                {"FPDJM", FROM, -212, +127, "QW", ""},
                                {"VFJTG", BETWEEN, 0, 0, "HQNCN", "FQFBDM"},
                                {"TR", FROM, -250, +91, "SFNCJ", ""},
                                {"CTQJD", IS, 16455, 16384, "", ""},
                                {"WBBMR", BETWEEN, 0, 0, "NWJNG", "VTS"},
                                {"WBPM", IS, 16246, 14010, "", ""},
                                {"KRSPF", FROM, -12, -82, "RMRKH", ""},
                                {"GBG", FROM, +0, -168, "JBJTGS", ""},
                                {"CBTCS", BETWEEN, 0, 0, "CBP", "FHFRGJ"},
                                {"GN", BETWEEN, 0, 0, "SNPWN", "VKT"},
                                {"RSHCQC", FROM, -92, +136, "KGQS", ""},
                                {"VBCRJ", IS, 16192, 14360, "", ""},
                                {"QTSW", BETWEEN, 0, 0, "SSTHW", "CJ"},
                                {"BSHCWB", BETWEEN, 0, 0, "QVMJJ", "RDFCTN"},
                                {"MKRWM", FROM, -45, -68, "HKWC", ""},
                                {"RKSN", BETWEEN, 0, 0, "FGH", "CRPC"},
                                {"WKVFRS", BETWEEN, 0, 0, "FVGF", "RR"},
                                {"PKVJQN", FROM, -70, -206, "VSVGQ", ""},
                                {"GQM", BETWEEN, 0, 0, "BCQM", "KN"},
                                {"PVSCGK", FROM, +13, +14, "HCNK", ""},
                                {"PHB", BETWEEN, 0, 0, "CGJJ", "QBNBQR"},
                                {"PNCFRW", IS, 16293, 14145, "", ""},
                                {"JHGBDW", FROM, +32, +98, "GN", ""},
                                {"PWNS", BETWEEN, 0, 0, "HMS", "RSJRQS"},
                                {"VS", BETWEEN, 0, 0, "FSJPM", "BQTWHJ"},
                                {"SWDV", FROM, -293, +121, "DJKFGS", ""},
                                {"WWKF", FROM, +254, +25, "THJNCM", ""},
                                {"DSFNPK", FROM, +183, +136, "KF", ""},
                                {"FQKNWC", FROM, +91, -62, "SBGVD", ""},
                                {"QNGTP", IS, 17570, 17799, "", ""},
                                {"BFGBRN", FROM, -118, -29, "TFK", ""},
                                {"NHNWHJ", FROM, -45, -68, "HKWC", ""},
                                {"RBDJ", IS, 17952, 15277, "", ""},
                                {"NGNBH", FROM, +90, +47, "VM", ""},
                                {"HQNCN", FROM, -9, +69, "BCKMW", ""},
                                {"CGNN", FROM, +60, +272, "SGHFDK", ""},
                                {"SNK", BETWEEN, 0, 0, "BMS", "FSJPM"},
                                {"PWWWH", IS, 17207, 17442, "", ""},
                                {"FNJH", FROM, -130, -3, "FMRSTC", ""},
                                {"RGG", FROM, -68, +373, "WHH", ""},
                                {"CFDJC", BETWEEN, 0, 0, "BM", "VQFST"},
                                {"KRK", BETWEEN, 0, 0, "VBCRJ", "PGJQTC"},
                                {"DBJV", FROM, +307, +151, "RKDHMV", ""},
                                {"TDVVF", IS, 16599, 16314, "", ""},
                                {"SVNTGJ", BETWEEN, 0, 0, "KRJ", "VFJTG"},
                                {"S", FROM, -14, +203, "JBNHSW", ""},
                                {"NQ", FROM, +199, +85, "CJ", ""},
                                {"WQR", FROM, -88, -327, "VF", ""},
                                {"PRCN", FROM, +233, -133, "KQTR", ""},
                                {"ST", FROM, -187, +36, "NSKVDT", ""},
                                {"RRNK", FROM, -30, -73, "WH", ""},
                                {"GFDQ", BETWEEN, 0, 0, "BPBBKH", "DMNFC"},
                                {"PKHVWC", BETWEEN, 0, 0, "CGBDQ", "BQGB"},
                                {"PHJBSQ", FROM, -76, -93, "MFQV", ""},
                                {"VRPNMG", FROM, -238, +136, "QVHQKC", ""},
                                {"SPKFN", IS, 17378, 15970, "", ""},
                                {"GGGPQ", FROM, -242, +14, "VWBFK", ""},
                                {"GJ", IS, 17231, 16503, "", ""},
                                {"PHB", BETWEEN, 0, 0, "NC", "DQDRSF"},
                                {"FHGD", BETWEEN, 0, 0, "MFJ", "WD"},
                                {"VVTNF", BETWEEN, 0, 0, "WTQC", "MJFQJ"},
                                {"QQB", IS, 17487, 15465, "", ""},
                                {"RCW", IS, 17753, 15440, "", ""},
                                {"JWKKG", FROM, +187, -143, "FRHSRS", ""},
                                {"PQTQ", IS, 16855, 16576, "", ""},
                                {"SVNTGJ", BETWEEN, 0, 0, "RHRRM", "KRJ"},
                                {"NGPW", FROM, +187, -143, "FRHSRS", ""},
                                {"BSBSV", BETWEEN, 0, 0, "W", "JW"},
                                {"QFQ", IS, 16949, 14794, "", ""},
                                {"GHG", FROM, -23, -282, "WWSD", ""},
                                {"NRRK", BETWEEN, 0, 0, "CGB", "PQGM"},
                                {"JWVWGQ", BETWEEN, 0, 0, "WVNTH", "STRPB"},
                                {"RSR", IS, 17460, 17147, "", ""},
                                {"GKF", FROM, +9, -69, "FQFBDM", ""},
                                {"NWMR", BETWEEN, 0, 0, "RHC", "FKS"},
                                {"VJJC", BETWEEN, 0, 0, "SGKJR", "TPPD"},
                                {"TQKHW", FROM, -142, -26, "SSTHW", ""},
                                {"KVVPNC", BETWEEN, 0, 0, "BHMD", "KFKS"},
                                {"WMWND", FROM, +55, -118, "SP", ""},
                                {"RHDNK", FROM, +65, -70, "MW", ""},
                                {"NPGQ", IS, 16421, 15598, "", ""},
                                {"TSHPS", FROM, -35, +14, "NW", ""},
                                {"BH", FROM, -103, -295, "KQ", ""},
                                {"VFQWH", FROM, +106, -274, "SSQ", ""},
                                {"VCWWM", FROM, +130, +159, "CBP", ""},
                                {"VGRMC", BETWEEN, 0, 0, "QGFQBC", "HQVG"},
                                {"RQKCQH", FROM, +19, -90, "QGK", ""},
                                {"BV", IS, 17037, 16443, "", ""},
                                {"RT", FROM, +22, +104, "JGPDN", ""},
                                {"HQQFW", BETWEEN, 0, 0, "BPSWR", "TTGQ"},
                                {"TKGCM", FROM, +50, -102, "KNFFH", ""},
                                {"HC", IS, 16421, 16664, "", ""},
                                {"VVF", BETWEEN, 0, 0, "NVD", "QCV"},
                                {"MQHRN", BETWEEN, 0, 0, "MMS", "MRH"},
                                {"SMFMHK", FROM, +209, +43, "MHM", ""},
                                {"TVR", BETWEEN, 0, 0, "GBG", "TJ"},
                                {"BKCTJ", FROM, -32, +147, "QFCF", ""},
                                {"QGFQBC", BETWEEN, 0, 0, "MJFQJ", "QBJD"},
                                {"VS", BETWEEN, 0, 0, "JWKKG", "JWVWGQ"},
                                {"JK", FROM, +52, +145, "SG", ""},
                                {"JCKB", BETWEEN, 0, 0, "PK", "WWSD"},
                                {"QWPPGW", FROM, +43, +75, "VN", ""},
                                {"TSFR", BETWEEN, 0, 0, "CPR", "MN"},
                                {"PPNM", FROM, +182, +11, "PRB", ""},
                                {"WFWQD", FROM, -216, -91, "SPW", ""},
                                {"KMPNK", BETWEEN, 0, 0, "QTQ", "FFCSSR"},
                                {"MSTH", FROM, -59, -4, "JMQ", ""},
                                {"SNPWN", BETWEEN, 0, 0, "CHPSK", "MB"},
                                {"R", FROM, -131, +61, "JNVFQS", ""},
                                {"TQD", FROM, +156, -79, "CGB", ""},
                                {"MQHD", FROM, +203, -21, "D", ""},
                                {"PRCN", IS, 17093, 15175, "", ""},
                                {"JFD", FROM, -60, -272, "NDKM", ""},
                                {"GWD", FROM, +271, +94, "CBTCS", ""},
                                {"SGVJGG", IS, 17432, 15030, "", ""},
                                {"RRVGP", BETWEEN, 0, 0, "QSBTN", "GC"},
                                {"WPTQS", FROM, +76, +93, "WSBDC", ""},
                                {"MBKNR", FROM, -37, -199, "BPSWR", ""},
                                {"GKK", BETWEEN, 0, 0, "MRQ", "WGMCS"},
                                {"PBS", FROM, +145, +93, "WS", ""},
                                {"GFDQ", BETWEEN, 0, 0, "VNHCGS", "TWC"},
                                {"WGRNP", BETWEEN, 0, 0, "GJ", "JVQMPN"},
                                {"FG", BETWEEN, 0, 0, "TGRBJ", "WQR"},
                                {"HMN", BETWEEN, 0, 0, "CPCDNV", "DGMJ"},
                                {"WJJP", BETWEEN, 0, 0, "QWFD", "TRMS"},
                                {"MHM", BETWEEN, 0, 0, "RHC", "FKS"},
                                {"KQ", BETWEEN, 0, 0, "NF", "WVNFT"},
                                {"SPWBK", IS, 17926, 15333, "", ""},
                                {"CR", FROM, +83, +267, "NG", ""},
                                {"DG", FROM, -225, -67, "QHKC", ""},
                                {"RRVGP", BETWEEN, 0, 0, "HWBHN", "WNKFHJ"},
                                {"HH", FROM, -32, -8, "KKDN", ""},
                                {"JMDM", BETWEEN, 0, 0, "QHVW", "HVQ"},
                                {"CWFG", BETWEEN, 0, 0, "NHJ", "RKHM"},
                                {"WBBMR", BETWEEN, 0, 0, "RT", "FSMT"},
                                {"GPCSHF", FROM, -93, -12, "FC", ""},
                                {"DWNP", FROM, +45, +98, "VR", ""},
                                {"NBW", IS, 17025, 16424, "", ""},
                                {"VRMNS", FROM, +126, +189, "GTWH", ""},
                                {"PJ", FROM, +184, +172, "GSNJC", ""},
                                {"KQWK", FROM, -86, -94, "KNFFH", ""},
                                {"HMN", IS, 16147, 13508, "", ""},
                                {"DVPPQ", FROM, -172, +231, "NN", ""},
                                {"PNKVF", IS, 17300, 15231, "", ""},
                                {"RC", FROM, +280, +121, "JTJDHQ", ""},
                                {"DFBKMB", BETWEEN, 0, 0, "DTHKT", "MGRVNC"},
                                {"VNPHPP", FROM, +188, -2, "VDWW", ""},
                                {"PPBCWC", BETWEEN, 0, 0, "BCKMW", "GKF"},
                                {"VTJW", FROM, +273, +172, "NK", ""},
                                {"CTG", FROM, -45, +43, "RGGPB", ""},
                                {"HQRD", IS, 17168, 17037, "", ""},
                                {"FJRGVD", BETWEEN, 0, 0, "PV", "CBJVVW"},
                                {"QPJ", BETWEEN, 0, 0, "QGBSDR", "WC"},
                                {"HH", BETWEEN, 0, 0, "QRPSJ", "QGHS"},
                                {"HQQFW", IS, 17599, 15239, "", ""},
                                {"VSD", IS, 16100, 13826, "", ""},
                                {"NTMS", FROM, -216, -91, "SPW", ""},
                                {"TQSG", FROM, -275, +90, "VHV", ""},
                                {"KSH", BETWEEN, 0, 0, "VK", "VSVGQ"},
                                {"WBPM", FROM, -172, +231, "NN", ""},
                                {"TVKBPT", IS, 16891, 14676, "", ""},
                                {"BMFR", BETWEEN, 0, 0, "HQNSW", "RMWJHR"},
                                {"VSNG", BETWEEN, 0, 0, "CNBDV", "TFGFFR"},
                                {"PDKJ", FROM, -62, +157, "FVGF", ""},
                                {"H", IS, 17023, 16238, "", ""},
                                {"SCK", IS, 16675, 15380, "", ""},
                                {"SSTHW", FROM, -199, -85, "PW", ""},
                                {"BFGBRN", BETWEEN, 0, 0, "KDDJBT", "GK"},
                                {"CHTWQV", BETWEEN, 0, 0, "KKRBVJ", "GMMTWM"},
                                {"SHQWFW", FROM, +71, -72, "QJFPT", ""},
                                {"VDN", BETWEEN, 0, 0, "FWWNKJ", "KQVQGP"},
                                {"CCB", IS, 17356, 15368, "", ""},
                                {"JDRC", BETWEEN, 0, 0, "MMS", "MRH"},
                                {"PGJQTC", IS, 15984, 13976, "", ""},
                                {"DDRJG", FROM, -251, -158, "RM", ""},
                                {"PGG", BETWEEN, 0, 0, "WNDB", "KK"},
                                {"DSSHD", BETWEEN, 0, 0, "KMMHW", "FD"},
                                {"CWCBQ", FROM, -288, -74, "CJS", ""},
                                {"HVJKMD", BETWEEN, 0, 0, "GPJF", "P"},
                                {"TQ", FROM, +309, -117, "GDTR", ""},
                                {"BWNCS", IS, 16011, 16164, "", ""},
                                {"RWCSRS", FROM, +171, +108, "BRPJC", ""},
                                {"SFGQHS", FROM, -242, +14, "VWBFK", ""},
                                {"QVMHVM", FROM, -118, -148, "G", ""},
                                {"NPPBDF", BETWEEN, 0, 0, "PV", "CBJVVW"},
                                {"VSVSQ", BETWEEN, 0, 0, "CP", "HKM"},
                                {"JCKB", BETWEEN, 0, 0, "PK", "GRKCTB"},
                                {"NC", IS, 17836, 15138, "", ""},
                                {"DC", BETWEEN, 0, 0, "VTMWGF", "NVDWQ"},
                                {"VWHG", BETWEEN, 0, 0, "CGJ", "QWDTR"},
                                {"FJMS", FROM, +93, +98, "QQB", ""},
                                {"MVJCFT", BETWEEN, 0, 0, "NWKW", "QGK"},
                                {"VTR", BETWEEN, 0, 0, "JBM", "WKV"},
                                {"JRPQ", IS, 16568, 14688, "", ""},
                                {"TT", BETWEEN, 0, 0, "K", "CMF"},
                                {"TDMNGM", BETWEEN, 0, 0, "JMDM", "JSKQ"},
                                {"RVDVV", FROM, +250, -91, "VC", ""},
                                {"HQH", IS, 17490, 15806, "", ""},
                                {"RS", BETWEEN, 0, 0, "FQJWMS", "JGKV"},
                                {"RNGP", FROM, -187, +6, "SMDVS", ""},
                                {"NNVG", BETWEEN, 0, 0, "VGBPJ", "SWFQQ"},
                                {"BVSPCM", FROM, +389, -23, "HBS", ""},
                                {"KV", BETWEEN, 0, 0, "TDSQ", "RRPSD"},
                                {"BTCM", BETWEEN, 0, 0, "TRGVNN", "HWQC"},
                                {"FWWNKJ", IS, 18087, 14701, "", ""},
                                {"GSN", BETWEEN, 0, 0, "HHCFQB", "MSPPRQ"},
                                {"TJ", BETWEEN, 0, 0, "VFG", "RDCDWV"},
                                {"PMQHS", FROM, +8, -295, "RGGPB", ""},
                                {"TKD", FROM, +97, +113, "GMC", ""},
                                {"DJKFGS", FROM, +176, -71, "WDHK", ""},
                                {"JSKQ", BETWEEN, 0, 0, "CCB", "QJNTGB"},
                                {"RRPSD", FROM, +47, +78, "FPDJM", ""},
                                {"RRNQH", FROM, +5, +134, "RHRRM", ""},
                                {"G", FROM, -20, +316, "VSDWF", ""},
                                {"WNKFHJ", BETWEEN, 0, 0, "SVB", "TWHDW"},
                                {"KRK", FROM, -251, -88, "TJGBWB", ""},
                                {"BCSF", BETWEEN, 0, 0, "WRMMSG", "JMBHPD"},
                                {"BCDBRH", FROM, +171, +108, "BRPJC", ""},
                                {"DDWFJ", BETWEEN, 0, 0, "WRCDN", "KPSC"},
                                {"BT", IS, 16609, 13138, "", ""},
                                {"QKKNN", IS, 17250, 16387, "", ""},
                                {"CQQFV", FROM, +176, -71, "WDHK", ""},
                                {"VFG", BETWEEN, 0, 0, "KVVPNC", "SGKHT"},
                                {"HFBCB", BETWEEN, 0, 0, "WNKFHJ", "HWBHN"},
                                {"FD", IS, 16700, 16658, "", ""},
                                {"HPRQ", BETWEEN, 0, 0, "TDPRWQ", "VSNG"},
                                {"QSBTN", FROM, -127, -149, "NPKWKW", ""},
                                {"RRNQH", FROM, +5, +134, "TKF", ""},
                                {"JF", FROM, +211, -9, "BSKMBQ", ""},
                                {"QKKKN", BETWEEN, 0, 0, "GPWKN", "FQKNWC"},
                                {"WKVFRS", FROM, -76, +302, "NFFPW", ""},
                                {"QTSDG", FROM, +127, +149, "GC", ""},
                                {"NS", FROM, +13, -132, "SDRHHS", ""},
                                {"TRNB", FROM, +184, -142, "MJGMT", ""},
                                {"DDFF", FROM, +248, -53, "MJK", ""},
                                {"KTM", FROM, -320, -370, "PWNS", ""},
                                {"BKGJK", BETWEEN, 0, 0, "WSBDC", "PHJBSQ"},
                                {"CHFWK", FROM, +59, +4, "HFDJBM", ""},
                                {"KPJPM", BETWEEN, 0, 0, "FP", "SKGWBB"},
                                {"JKCM", BETWEEN, 0, 0, "FWV", "PP"},
                                {"VFCFCM", BETWEEN, 0, 0, "VWK", "RV"},
                                {"PDBH", FROM, +397, -68, "FFFTB", ""},
                                {"BQND", BETWEEN, 0, 0, "TGNQT", "BNRTGW"},
                                {"SNK", BETWEEN, 0, 0, "DWNP", "VRM"},
                                {"KPJPM", IS, 16321, 14388, "", ""},
                                {"DQ", FROM, +88, +327, "TGRBJ", ""},
                                {"FF", BETWEEN, 0, 0, "DVDPHV", "M"},
                                {"GMM", FROM, +84, -355, "HVQ", ""},
                                {"QSDPG", FROM, -137, +21, "NJC", ""},
                                {"CD", IS, 17514, 16918, "", ""},
                                {"MQHRN", BETWEEN, 0, 0, "PKST", "BP"},
                                {"MRN", BETWEEN, 0, 0, "KMJ", "KN"},
                                {"MG", IS, 17133, 16396, "", ""},
                                {"GFP", FROM, +52, +235, "VHQNGB", ""},
                                {"VW", BETWEEN, 0, 0, "JFD", "SGHFDK"},
                                {"JWPG", BETWEEN, 0, 0, "BPBBKH", "DMNFC"},
                                {"TCJNW", IS, 17580, 15111, "", ""},
                                {"CDGSS", BETWEEN, 0, 0, "JMQ", "CHFWK"},
                                {"DBB", IS, 16025, 13603, "", ""},
                                {"MSC", BETWEEN, 0, 0, "WKKRPM", "NWQHQ"},
                                {"HFKD", IS, 16648, 17069, "", ""},
                                {"CCCBT", BETWEEN, 0, 0, "WGR", "DJ"},
                                {"NW", IS, 17395, 16936, "", ""},
                                {"TKGCM", FROM, +50, -102, "WMJ", ""},
                                {"TC", FROM, -173, -256, "GCRR", ""},
                                {"WWFNHW", FROM, +80, -31, "TJNNC", ""},
                                {"GHPHC", FROM, +32, +261, "QSD", ""},
                                {"FFGN", FROM, -161, -6, "MR", ""},
                                {"MSC", BETWEEN, 0, 0, "MBKNR", "VRBV"},
                                {"STMC", FROM, -45, -98, "VRM", ""},
                                {"B", IS, 16908, 16956, "", ""},
                                {"WW", IS, 16954, 16636, "", ""},
                                {"KPTPQV", BETWEEN, 0, 0, "FNJH", "PQ"},
                                {"KMMHW", BETWEEN, 0, 0, "FR", "RKKJW"},
                                {"VVTNF", BETWEEN, 0, 0, "SMH", "BWVNK"},
                                {"DV", BETWEEN, 0, 0, "GDJJ", "PDK"},
                                {"NSQKJ", FROM, +205, +84, "VKT", ""},
                                {"QGHRTB", FROM, +100, +163, "BH", ""},
                                {"QHVW", FROM, -84, +355, "CHFPC", ""},
                                {"SSQ", IS, 15814, 13722, "", ""},
                                {"FHFRGJ", FROM, -130, -159, "TBWBB", ""},
                                {"NMVSSV", IS, 16996, 14899, "", ""},
                                {"BDMK", IS, 17863, 15205, "", ""},
                                {"WHH", BETWEEN, 0, 0, "HBNF", "NFFPW"},
                                {"RCVD", BETWEEN, 0, 0, "DVDPHV", "M"},
                                {"BSN", BETWEEN, 0, 0, "FJQ", "BPF"},
                                {"MVJCFT", BETWEEN, 0, 0, "HK", "QGK"},
                                {"QBJD", BETWEEN, 0, 0, "DQKF", "MJC"},
                                {"VSDWF", FROM, +193, +33, "WPWBF", ""},
                                {"BSHCWB", FROM, +393, -4, "SS", ""},
                                {"VRBV", IS, 17791, 15279, "", ""},
                                {"PB", BETWEEN, 0, 0, "QGBSDR", "WC"},
                                {"HQVG", IS, 17960, 15107, "", ""},
                                {"QPRHSH", IS, 16095, 16484, "", ""},
                                {"RBQ", BETWEEN, 0, 0, "QJRR", "SPWBK"},
                                {"CRV", FROM, -208, -97, "MT", ""},
                                {"NK", BETWEEN, 0, 0, "WQVSJ", "SWBM"},
                                {"RJNK", IS, 16730, 13776, "", ""},
                                {"BPF", FROM, +6, -27, "WKKRPM", ""},
                                {"TCJNW", BETWEEN, 0, 0, "QCV", "NVD"},
                                {"JNVFQS", FROM, +168, -78, "HQRD", ""},
                                {"DBGBHF", IS, 17408, 15095, "", ""},
                                {"NQW", BETWEEN, 0, 0, "QTSSHR", "BB"},
                                {"SV", BETWEEN, 0, 0, "NSQKJ", "JDRJ"},
                                {"JQM", FROM, +71, -18, "HR", ""},
                                {"FDB", IS, 16803, 16461, "", ""},
                                {"HK", FROM, -76, +302, "NFFPW", ""},
                                {"SSBTG", FROM, +9, +60, "SRQPW", ""},
                                {"SJTNGH", FROM, +233, -133, "KQTR", ""},
                                {"KM", BETWEEN, 0, 0, "BG", "VRPNMG"},
                                {"GVDBTG", BETWEEN, 0, 0, "RP", "FHBCB"},
                                {"SRQPW", FROM, +95, -53, "RHWSR", ""},
                                {"BMW", FROM, -48, -102, "GWD", ""},
                                {"CSCCN", BETWEEN, 0, 0, "PRB", "BT"},
                                {"TC", BETWEEN, 0, 0, "GPCSHF", "SVB"},
                                {"KTMM", BETWEEN, 0, 0, "RS", "DVCGRH"},
                                {"CVCVPS", BETWEEN, 0, 0, "V", "QRPB"},
                                {"CCCBT", BETWEEN, 0, 0, "RCVD", "SJCD"},
                                {"JGPP", BETWEEN, 0, 0, "RSHCQC", "RMJR"},
                                {"GSQTC", FROM, +345, -133, "NBW", ""},
                                {"TDW", BETWEEN, 0, 0, "WMB", "JBN"},
                                {"BVSPCM", IS, 17052, 15878, "", ""},
                                {"VT", BETWEEN, 0, 0, "SKGWBB", "FP"},
                                {"KGKB", BETWEEN, 0, 0, "PVSCGK", "HGQM"},
                                {"NSPDJ", IS, 17155, 17049, "", ""},
                                {"GVDBTG", BETWEEN, 0, 0, "RP", "TNTW"},
                                {"MCFNDP", BETWEEN, 0, 0, "MT", "JRPQ"},
                                {"TGQQKH", FROM, +311, +34, "SNSFMD", ""},
                                {"PQC", FROM, -72, -325, "TT", ""},
                                {"QSDPG", BETWEEN, 0, 0, "JDRJ", "FRFSWD"},
                                {"RNRSFD", BETWEEN, 0, 0, "HGKR", "PBN"},
                                {"JBNT", FROM, -262, +84, "NHNWHJ", ""},
                                {"BMW", FROM, -48, -102, "VTS", ""},
                                {"JTJDHQ", IS, 17105, 14930, "", ""},
                                {"GHG", FROM, -23, -282, "CWFG", ""},
                                {"NBHH", FROM, +190, +242, "RMNHJK", ""},
                                {"NPGQ", FROM, -169, +241, "JF", ""},
                                {"VTR", BETWEEN, 0, 0, "TF", "DHW"},
                                {"WVNFT", BETWEEN, 0, 0, "MP", "HSGVVV"},
                                {"KMPNK", BETWEEN, 0, 0, "QTQ", "KDDJBT"},
                                {"NHP", FROM, +328, -46, "PQTQ", ""},
                                {"WNDB", IS, 16989, 15564, "", ""},
                                {"JNVJ", IS, 16876, 16870, "", ""},
                                {"BM", FROM, -78, -69, "QGHS", ""},
                                {"MHRWJ", FROM, +71, +240, "NMC", ""},
                                {"BKCTJ", FROM, -32, +147, "MQNMD", ""},
                                {"PNCFRW", BETWEEN, 0, 0, "RVDVV", "SFNCJ"},
                                {"MBMWFN", FROM, +208, -78, "FQKNWC", ""},
                                {"NDM", FROM, -143, +233, "VVTD", ""},
                                {"PVMVHT", FROM, +107, -81, "TSFR", ""},
                                {"JRVTS", BETWEEN, 0, 0, "KCGD", "JCTQTN"},
                                {"CMCCSC", BETWEEN, 0, 0, "VW", "HF"},
                                {"JG", IS, 17482, 15006, "", ""},
                                {"KSRBWT", BETWEEN, 0, 0, "WB", "CKW"},
                                {"RDCDWV", BETWEEN, 0, 0, "JT", "JJPKW"},
                                {"VNPHPP", FROM, +188, -2, "PP", ""},
                                {"CKGQ", IS, 16902, 14379, "", ""},
                                {"BVJKK", BETWEEN, 0, 0, "WJ", "WJFC"},
                                {"CVGN", BETWEEN, 0, 0, "PNKVF", "HRV"},
                                {"PKHVWC", IS, 17666, 14511, "", ""},
                                {"SHRPF", BETWEEN, 0, 0, "SNK", "TDW"},
                                {"SVGTDN", BETWEEN, 0, 0, "SDRHHS", "MRMH"},
                                {"TJNNC", BETWEEN, 0, 0, "QNGTP", "KP"},
                                {"HV", BETWEEN, 0, 0, "JH", "WKV"},
                                {"WJ", FROM, -107, +5, "CFGDDQ", ""},
                                {"RRNK", BETWEEN, 0, 0, "NBJW", "RJ"},
                                {"NWQHQ", FROM, -6, +27, "FJQ", ""},
                                {"CDNV", FROM, +412, -26, "TDMNGM", ""},
                                {"QFCF", BETWEEN, 0, 0, "VN", "NQTMR"},
                                {"DTHKT", IS, 17901, 17563, "", ""},
                                {"SP", BETWEEN, 0, 0, "KPTPQV", "BGSKRH"},
                                {"GMVPNK", BETWEEN, 0, 0, "DJQR", "VRGFD"},
                                {"FFFTB", FROM, -42, -21, "MTDQN", ""},
                                {"NTRH", IS, 17953, 15148, "", ""},
                                {"QFQ", BETWEEN, 0, 0, "KV", "PRC"},
                                {"DGMJ", FROM, +89, -148, "DVHT", ""},
                                {"SWDV", IS, 16170, 15642, "", ""},
                                {"WJJP", IS, 17030, 14932, "", ""},
                                {"DSHW", BETWEEN, 0, 0, "DMNDJF", "TQCVBT"},
                                {"SGKHT", BETWEEN, 0, 0, "NR", "DTF"},
                                {"FHGD", BETWEEN, 0, 0, "WVTHR", "WD"},
                                {"NSBJJN", FROM, +40, +169, "BKGJK", ""},
                                {"KQWK", FROM, -86, -94, "KCRR", ""},
                                {"VDTR", BETWEEN, 0, 0, "NJKQS", "GBBM"},
                                {"JVQMPN", BETWEEN, 0, 0, "VP", "NSPDJ"},
                                {"HSGVVV", IS, 17060, 16918, "", ""},
                                {"WMJ", FROM, +31, +226, "BGMWK", ""},
                                {"RGJJQQ", FROM, -82, +181, "JVDVCS", ""},
                                {"CRC", FROM, +101, -196, "GGSJ", ""},
                                {"QTKMV", IS, 16232, 16082, "", ""},
                                {"SCRD", BETWEEN, 0, 0, "SFFS", "GFPFB"},
                                {"JNQT", BETWEEN, 0, 0, "CCCFCG", "GVKGH"},
                                {"HSVRF", FROM, -115, +36, "DNF", ""},
                                {"KKRBVJ", IS, 16280, 13986, "", ""},
                                {"DJK", FROM, -60, -109, "TKF", ""},
                                {"QRPSJ", FROM, +78, +69, "RWSTHF", ""},
                                {"VDWW", IS, 17130, 15123, "", ""},
                                {"PPMDF", FROM, -7, +35, "BFDS", ""},
                                {"TJFNDN", BETWEEN, 0, 0, "DNF", "JJJ"},
                                {"RR", FROM, +62, -157, "JQPJR", ""},
                                {"WGRJ", FROM, -59, +160, "GHPHC", ""},
                                {"FMWQR", BETWEEN, 0, 0, "KPQRR", "MBQ"},
                                {"MBQ", BETWEEN, 0, 0, "DVM", "DBVJ"},
                                {"DDRJG", BETWEEN, 0, 0, "NBHGS", "NJ"},
                                {"FMWQR", BETWEEN, 0, 0, "VGBPJ", "KPQRR"},
                                {"VPKJ", IS, 16576, 14280, "", ""},
                                {"GNMWQN", BETWEEN, 0, 0, "CNBDV", "TFGFFR"},
                                {"CSCCN", IS, 16533, 13387, "", ""},
                                {"WRMMSG", BETWEEN, 0, 0, "PR", "HFKD"},
                                {"DSHW", FROM, -143, -21, "PPNM", ""},
                                {"GMC", FROM, +110, +203, "VVF", ""},
                                {"DVKF", BETWEEN, 0, 0, "CWVNRP", "SFGQHS"},
                                {"WS", BETWEEN, 0, 0, "DNP", "DJTND"},
                                {"QSD", IS, 18070, 17098, "", ""},
                                {"CSRSQH", BETWEEN, 0, 0, "DKQCK", "BPM"},
                                {"MBH", BETWEEN, 0, 0, "QJFPT", "BQ"},
                                {"JMBHPD", IS, 16745, 17128, "", ""},
                                {"VK", FROM, +70, +206, "GCDM", ""},
                                {"GMJS", BETWEEN, 0, 0, "NH", "GMMTWM"},
                                {"RRN", BETWEEN, 0, 0, "RWSTHF", "BM"},
                                {"JQM", BETWEEN, 0, 0, "VNHCGS", "TWC"},
                                {"NWKPTB", FROM, -72, -114, "GQ", ""},
                                {"RMJR", BETWEEN, 0, 0, "KM", "RHDNK"},
                                {"TK", FROM, -15, +315, "TN", ""},
                                {"WSHW", FROM, +337, +74, "DJ", ""},
                                {"PVMVHT", BETWEEN, 0, 0, "QPJ", "BBMN"},
                                {"CNSJGB", BETWEEN, 0, 0, "MNV", "HQT"},
                                {"DMHV", FROM, -91, +276, "RMRKH", ""},
                                {"CTGCNP", FROM, -89, +148, "CPCDNV", ""},
                                {"JVHQS", FROM, +7, -144, "FJMS", ""},
                                {"SMH", IS, 18087, 15666, "", ""},
                                {"RMRVD", BETWEEN, 0, 0, "TFK", "GMMPT"},
                                {"BCDBRH", BETWEEN, 0, 0, "HS", "FSWQ"},
                                {"JDRC", FROM, +316, -148, "SGSND", ""},
                                {"BMRMB", IS, 16574, 15214, "", ""},
                                {"SH", FROM, -20, +91, "TFFTVC", ""},
                                {"BC", BETWEEN, 0, 0, "HC", "QPRHSH"},
                                {"RGG", BETWEEN, 0, 0, "NRDS", "VWFNK"},
                                {"HR", FROM, +201, -45, "QDVTMN", ""},
                                {"VHQNGB", FROM, +17, +79, "MBH", ""},
                                {"TRP", FROM, -146, +20, "KQQP", ""},
                                {"QQPC", IS, 17114, 17202, "", ""},
                                {"K", IS, 17741, 17196, "", ""},
                                {"RHTWFW", FROM, +90, +47, "VM", ""},
                                {"HV", BETWEEN, 0, 0, "JH", "SV"},
                                {"KMQFT", FROM, -325, +69, "CRC", ""},
                                {"HNB", IS, 17308, 17666, "", ""},
                                {"VT", FROM, +41, -256, "SK", ""},
                                {"QR", BETWEEN, 0, 0, "WBPDW", "RBDJ"},
                                {"KGKB", BETWEEN, 0, 0, "KQBCP", "WWWG"},
                                {"SQSP", FROM, -178, -148, "RFJ", ""},
                                {"TRNB", FROM, -217, +15, "NDJHN", ""},
                                {"FPHJC", BETWEEN, 0, 0, "WKMRPP", "QNVFB"},
                                {"VN", FROM, -145, +135, "RJBJH", ""},
                                {"JKCM", BETWEEN, 0, 0, "JSVVN", "KCRR"},
                                {"HQK", BETWEEN, 0, 0, "FDSQK", "GDTR"},
                                {"RNRSFD", FROM, -60, -19, "BMFR", ""},
                                {"PMQHS", FROM, +8, -295, "JDRC", ""},
                                {"JD", BETWEEN, 0, 0, "DWSB", "TM"},
                                {"BB", FROM, -7, +35, "BFDS", ""},
                                {"GMWD", FROM, -8, -348, "DSFNPK", ""},
                                {"GGGPQ", FROM, -107, +5, "CFGDDQ", ""},
                                {"KSH", FROM, +240, -398, "PPBCWC", ""},
                                {"HQNSW", BETWEEN, 0, 0, "PKHVWC", "CC"},
                                {"JBJTGS", BETWEEN, 0, 0, "R", "KBGSR"},
                                {"CFWT", FROM, -239, -221, "HQRWP", ""},
                                {"KQVQGP", IS, 17575, 15389, "", ""},
                                {"PGKJHW", BETWEEN, 0, 0, "VCWWM", "TBWBB"},
                                {"DBGBHF", FROM, +82, +98, "VPFC", ""},
                                {"GWQMW", BETWEEN, 0, 0, "F", "RKHT"},
                                {"GBBM", BETWEEN, 0, 0, "FMRSTC", "CGGTG"},
                                {"QKM", BETWEEN, 0, 0, "NNJ", "PC"},
                                {"TB", FROM, -217, +15, "NDJHN", ""},
                                {"NDPQT", FROM, -121, -58, "P", ""},
                                {"NSKVDT", FROM, +235, -187, "FK", ""},
                                {"NKCH", FROM, -161, +47, "KSRBWT", ""},
                                {"FSWQ", FROM, -30, +119, "CM", ""},
                                {"PKST", FROM, -12, +225, "WWKF", ""},
                                {"JKRWNS", IS, 17132, 14787, "", ""},
                                {"KMQFT", BETWEEN, 0, 0, "GKK", "TN"},
                                {"X", FROM, +432, -120, "RWCSRS", ""},
                                {"GHFVPM", IS, 15953, 13841, "", ""},
                                {"JK", FROM, -178, -148, "RFJ", ""},
                                {"WKVS", FROM, -32, -8, "KKDN", ""},
                                {"VFCFCM", BETWEEN, 0, 0, "RV", "HQNSW"},
                                {"JRVTS", BETWEEN, 0, 0, "WSHW", "CV"},
                                {"RFC", BETWEEN, 0, 0, "NGWRC", "QBNBQR"},
                                {"TDSQ", BETWEEN, 0, 0, "JCTQTN", "KCGD"},
                                {"VQNGT", FROM, +235, -187, "FK", ""},
                                {"JBN", FROM, -91, +62, "GPWKN", ""},
                                {"NNVG", BETWEEN, 0, 0, "QBHSDP", "SWFQQ"},
                                {"VGRMC", BETWEEN, 0, 0, "WWWG", "KQBCP"},
                                {"NHFC", IS, 16627, 14956, "", ""},
                                {"VP", BETWEEN, 0, 0, "PGTF", "CD"},
                                {"DMHV", FROM, -91, +276, "FSMT", ""},
                                {"RKKJW", IS, 16611, 16690, "", ""},
                                {"VS", BETWEEN, 0, 0, "JGQDGP", "SHQWFW"},
                                {"WNPWHW", IS, 16966, 17211, "", ""},
                                {"KPBTM", IS, 17828, 15556, "", ""},
                                {"JSJCJJ", FROM, +113, +170, "MSHV", ""},
                                {"CMR", BETWEEN, 0, 0, "FRHDNT", "PMFHFB"},
                                {"RKHM", BETWEEN, 0, 0, "NBHGS", "NJ"},
                                {"WQR", FROM, +233, -106, "PJM", ""},
                                {"DTF", BETWEEN, 0, 0, "RKPF", "H"},
                                {"MP", IS, 16970, 17096, "", ""},
                                {"NNJ", BETWEEN, 0, 0, "GF", "CFCFBH"},
                                {"PTG", FROM, +188, -82, "JBCF", ""},
                                {"KWGC", BETWEEN, 0, 0, "GMWD", "DC"},
                                {"KBGSR", BETWEEN, 0, 0, "GSQTC", "DG"},
                                {"WQBHP", BETWEEN, 0, 0, "CP", "SPKFN"},
                                {"PGG", BETWEEN, 0, 0, "WFFMG", "KK"},
                                {"CFTSJG", BETWEEN, 0, 0, "TVR", "CCCD"},
                                {"TQSG", BETWEEN, 0, 0, "NDPQT", "RB"},
                                {"TTGQ", BETWEEN, 0, 0, "NTC", "RQPB"},
                                {"SKWQPN", FROM, -16, +246, "GK", ""},
                                {"TM", FROM, +120, -148, "SH", ""},
                                {"DVKF", BETWEEN, 0, 0, "MQVH", "CWVNRP"},
                                {"WGS", BETWEEN, 0, 0, "PNTBB", "CCKS"},
                                {"RM", FROM, -135, -16, "JGPDN", ""},
                                {"HFJT", FROM, -239, -63, "PB", ""},
                                {"RQPK", BETWEEN, 0, 0, "PQC", "WGRNP"},
                                {"WVTHR", BETWEEN, 0, 0, "STMC", "VR"},
                                {"VMVMNP", BETWEEN, 0, 0, "WFB", "KWV"},
                                {"NSNG", FROM, +18, -121, "SJTNGH", ""},
                                {"DVCGRH", BETWEEN, 0, 0, "HJT", "HCNK"},
                                {"QKM", BETWEEN, 0, 0, "CPR", "MN"},
                                {"NM", FROM, +184, +61, "QGHRTB", ""},
                                {"MRMH", FROM, -13, +132, "JRBV", ""},
                                {"JJPKW", BETWEEN, 0, 0, "CVCVPS", "QVMHVM"},
                                {"JP", BETWEEN, 0, 0, "JGPP", "CNJM"},
                                {"GT", BETWEEN, 0, 0, "NBJW", "RJ"},
                                {"JJJ", FROM, +115, -36, "HRKMMR", ""},
                                {"KQTR", BETWEEN, 0, 0, "JHSH", "CRPC"},
                                {"GRVPD", FROM, -178, -229, "NTQC", ""},
                                {"WTQC", IS, 17860, 15779, "", ""},
                                {"NPPBDF", BETWEEN, 0, 0, "CHPSK", "MB"},
                                {"MSPKSK", IS, 16637, 16340, "", ""},
                                {"HQH", BETWEEN, 0, 0, "BWVNK", "MJK"},
                                {"JNQT", FROM, -99, -147, "NQW", ""},
                                {"SKJTD", IS, 17443, 16812, "", ""},
                                {"KTMM", BETWEEN, 0, 0, "DKQCK", "BQTWHJ"},
                                {"FQFJ", BETWEEN, 0, 0, "PKST", "TSFR"},
                                {"DWSB", BETWEEN, 0, 0, "HM", "NBSQQS"},
                                {"CGGTG", FROM, +130, +3, "PQ", ""},
                                {"QHKC", IS, 17729, 16592, "", ""},
                                {"RCW", BETWEEN, 0, 0, "HSVRF", "HRKMMR"},
                                {"WN", FROM, -387, -82, "WGRJ", ""},
                                {"CRV", FROM, -208, -97, "TNTW", ""},
                                {"SVGTDN", IS, 17286, 15561, "", ""},
                                {"JKRWNS", BETWEEN, 0, 0, "MJC", "DQKF"},
                                {"JBNHSW", BETWEEN, 0, 0, "B", "JNVJ"},
                                {"RJNK", BETWEEN, 0, 0, "CFCFBH", "GF"},
                                {"PQGM", FROM, -156, +79, "FQVQF", ""},
                                {"MHRWJ", FROM, +71, +240, "WFWQD", ""},
                                {"RRN", FROM, +190, -65, "KDT", ""},
                                {"PDBH", FROM, +397, -68, "CCCFCG", ""},
                                {"SGH", BETWEEN, 0, 0, "BNRTGW", "TGNQT"},
                                {"VDTR", BETWEEN, 0, 0, "KPBTM", "NJKQS"},
                                {"HSSF", IS, 16476, 16728, "", ""},
                                {"QBSDG", IS, 16282, 15588, "", ""},
                                {"BQND", FROM, +54, -171, "HMMQ", ""},
                                {"HJT", FROM, -13, -14, "HGQM", ""},
                                {"CKGQ", BETWEEN, 0, 0, "QVMJJ", "RDFCTN"},
                                {"HGKR", FROM, +93, +12, "SVB", ""},
                                {"FR", FROM, +117, +220, "QTKMV", ""},
                                {"WBPDW", IS, 18174, 15127, "", ""},
                                {"HRKMMR", BETWEEN, 0, 0, "WTQC", "TPS"},
                                {"TVKBPT", FROM, +168, +175, "CDGSS", ""},
                                {"NF", FROM, +143, -227, "NBHH", ""},
                                {"JBNT", FROM, -262, +84, "FHBCB", ""},
                                {"GCRR", BETWEEN, 0, 0, "PMTFSN", "TRP"},
                                {"Q", FROM, +167, -113, "PWWWH", ""},
                                {"CC", IS, 17628, 14597, "", ""},
                                {"GT", BETWEEN, 0, 0, "CHFPC", "GMM"},
                                {"VHQNGB", BETWEEN, 0, 0, "DNP", "DJTND"},
                                {"NMC", IS, 16212, 14621, "", ""},
                                {"PBS", FROM, -1, +168, "SQSP", ""},
                                {"CJS", BETWEEN, 0, 0, "RQPB", "NTC"},
                                {"PR", IS, 16598, 16799, "", ""},
                                {"JW", BETWEEN, 0, 0, "GWQMW", "BV"},
                                {"QJRR", IS, 17750, 15483, "", ""},
                                {"KV", BETWEEN, 0, 0, "SFFS", "SP"},
                                {"VPFC", FROM, -117, -232, "DTFD", ""},
                                {"SPKFN", BETWEEN, 0, 0, "KT", "TKD"},
                                {"CM", BETWEEN, 0, 0, "TPPD", "SGKJR"},
                                {"CCCD", FROM, -277, +0, "MQHD", ""},
                                {"KMRM", BETWEEN, 0, 0, "WCFCD", "JBKFK"},
                                {"HFJT", FROM, -239, -63, "VQNGT", ""},
                                {"FWV", FROM, +211, -9, "BSKMBQ", ""},
                                {"CG", BETWEEN, 0, 0, "Q", "WN"},
                                {"BJRG", FROM, +134, -80, "PDK", ""},
                                {"FQTJQ", BETWEEN, 0, 0, "NDM", "NHJ"},
                                {"BMH", BETWEEN, 0, 0, "JP", "C"},
                                {"VTJW", BETWEEN, 0, 0, "HVC", "GVKGH"},
                                {"HM", BETWEEN, 0, 0, "QQPC", "TSHPS"},
                                {"VPFC", BETWEEN, 0, 0, "FC", "HGKR"},
                                {"J", BETWEEN, 0, 0, "FFGN", "VVMKV"},
                                {"RFVH", FROM, -114, +294, "RSR", ""},
                                {"PSBPHB", BETWEEN, 0, 0, "TJWVN", "RKDHMV"},
                                {"FG", FROM, -205, +152, "SGH", ""},
                                {"NNHHPT", IS, 16954, 16955, "", ""},
                                {"SRQPW", BETWEEN, 0, 0, "TQD", "FQVQF"},
                                {"RFC", BETWEEN, 0, 0, "CPPBMQ", "NGWRC"},
                                {"HRVDV", FROM, -11, -29, "GMH", ""},
                                {"GMH", FROM, +184, -142, "MJGMT", ""},
                                {"BF", IS, 17073, 17033, "", ""},
                                {"DDWFJ", BETWEEN, 0, 0, "HHCFQB", "MSPPRQ"},
                                {"NGNBH", FROM, +62, +14, "RBQ", ""},
                                {"GSN", FROM, -251, -88, "TJGBWB", ""},
                                {"QVHQKC", IS, 17334, 17172, "", ""},
                                {"DQDRSF", IS, 17662, 15312, "", ""},
                                {"FPHJC", BETWEEN, 0, 0, "QJNTGB", "WKMRPP"},
                                {"HF", BETWEEN, 0, 0, "NDKM", "CGNN"},
                                {"JT", BETWEEN, 0, 0, "DSSHD", "RFVH"},
                                {"VSD", BETWEEN, 0, 0, "QTSDG", "NPKWKW"},
                                {"HRVDV", BETWEEN, 0, 0, "TQCVBT", "DMNDJF"},
                                {"DNNRFF", FROM, -97, +6, "SSQ", ""},
                                {"BTCM", IS, 17669, 14967, "", ""},
                                {"NR", BETWEEN, 0, 0, "CTQJD", "TDVVF"},
                                {"PVDB", BETWEEN, 0, 0, "HQT", "MNV"},
                                {"TKD", FROM, +97, +113, "CDNV", ""},
                                {"BQ", BETWEEN, 0, 0, "TR", "VC"},
                                {"KP", BETWEEN, 0, 0, "CG", "GTTM"},
                                {"BGMWK", FROM, +103, -111, "SDQWDJ", ""},
                                {"DBB", FROM, -18, +11, "MSHV", ""},
                                {"KN", FROM, -143, +233, "VVTD", ""},
                                {"FJ", FROM, -30, -73, "WH", ""},
                                {"CMR", FROM, -165, +133, "BDMK", ""},
                                {"BSN", IS, 17745, 14989, "", ""},
                                {"F", FROM, +26, -223, "HSSF", ""},
                                {"NDP", FROM, +2, -272, "CCB", ""},
                                {"PVDB", FROM, +88, +251, "TG", ""},
                                {"MKRWM", BETWEEN, 0, 0, "VWK", "NWKW"},
                                {"HKM", FROM, -142, +111, "NSDMT", ""},
                                {"HKJF", IS, 17549, 15064, "", ""},
                                {"WMWND", FROM, +55, -118, "WFFMG", ""},
                                {"QBHSDP", BETWEEN, 0, 0, "MQVH", "RGGPB"},
                                {"NRRK", FROM, +393, -4, "SS", ""},
                                {"RHTWFW", FROM, -142, +111, "NSDMT", ""},
                                {"TFFTVC", IS, 17014, 17391, "", ""},
                                {"SGQVD", IS, 16726, 16470, "", ""},
                                {"WPWBF", BETWEEN, 0, 0, "SGQVD", "WW"},
                                {"NSNG", FROM, +18, -121, "FJRGVD", ""},
                                {"FJWNB", BETWEEN, 0, 0, "PMFHFB", "FRHDNT"},
                                {"SFGQHS", BETWEEN, 0, 0, "PTFDM", "RKHM"},
                                {"NGPW", BETWEEN, 0, 0, "NCQKW", "CPPBMQ"}};

constexpr Location input_test[]{
    {"A", IS, 10606, 13707, "", ""}, {"B", FROM, +17, -161, "A", ""},
    {"C", FROM, -91, +60, "D", ""},  {"E", IS, 10379, 13888, "", ""},
    {"G", FROM, +0, -0, "H", ""},    {"SHOVEL", BETWEEN, 0, 0, "F", "C"},
    {"F", IS, 9960, 13817, "", ""},  {"D", BETWEEN, 0, 0, "E", "B"}};
//  auto &input = input_test;
auto &input = input_real;

using LocationMap = std::map<std::string_view, std::vector<Location>>;

Point get_exact_location(
    std::string_view desired_id,
    std::map<std::string_view, std::optional<Point>> &exact_location,
    const LocationMap &location_map,
    ll max_iterations = std::numeric_limits<ll>::max()) {

  bool updated = false;
  ll iterations = 0;
  do {
    iterations++;

    if (iterations % 1000 == 0) {
      std::cout << "Iteration: " << iterations << std::endl;
    }
    if (iterations >= max_iterations) {
      std::cout << "Reached max iterations: " << max_iterations << std::endl;
      return Point{0, 0};
    }

    std::set<std::string_view> unresolved_ids;
    for (const auto &[id, loc] : exact_location) {
      if (!loc.has_value()) {
        unresolved_ids.insert(id);
        // std::cout << "ID: " << id << " ?" << std::endl;
      } else {
        // std::cout << "ID: " << id << " = (" << loc->x << ", " << loc->y <<
        // ")" << std::endl;
      }
    }

    updated = false;
    for (const auto &unresolved_id : unresolved_ids) {
      auto location_entry_it = location_map.find(unresolved_id);
      if (location_entry_it == location_map.end()) {
        std::cout << "Location entry not found for unresolved ID: "
                  << unresolved_id << std::endl;
        continue;
      }
      for (auto &loc_entry : location_entry_it->second) {
        if (loc_entry.type == FROM) {
          const auto &from_id = loc_entry.first;
          auto maybe_exact_from = exact_location[from_id];
          if (!maybe_exact_from.has_value()) {
            continue;
          }
          const auto from_point = *maybe_exact_from;
          exact_location[unresolved_id] =
              Point{from_point.x + loc_entry.x, from_point.y + loc_entry.y};
          updated = true;

        } else if (loc_entry.type == BETWEEN) {
          const auto &first_id = loc_entry.first;
          const auto &second_id = loc_entry.second;
          auto maybe_exact_first = exact_location[first_id];
          if (!maybe_exact_first.has_value()) {
            continue;
          }
          auto maybe_exact_second = exact_location[second_id];
          if (!maybe_exact_second.has_value()) {
            continue;
          }
          const auto first_point = *maybe_exact_first;
          const auto second_point = *maybe_exact_second;
          exact_location[unresolved_id] =
              Point{(first_point.x + second_point.x) / 2,
                    (first_point.y + second_point.y) / 2};
          updated = true;
        } else if (loc_entry.type == MY_RULE_ON_THE_OTHER_END) {
          // first - center
          // second - other end
          // id -> calculated as the reflection of the other end across the
          // center
          const auto &first_id = loc_entry.first;
          const auto &second_id = loc_entry.second;
          auto maybe_exact_first = exact_location[first_id];
          if (!maybe_exact_first.has_value()) {
            continue;
          }
          auto maybe_exact_second = exact_location[second_id];
          if (!maybe_exact_second.has_value()) {
            continue;
          }
          const auto first_point = *maybe_exact_first;
          const auto second_point = *maybe_exact_second;
          auto delta = Point{first_point.x - second_point.x,
                             first_point.y - second_point.y};
          exact_location[unresolved_id] =
              Point{first_point.x + delta.x, first_point.y + delta.y};
        }
      }
    }
  } while (exact_location.at(desired_id) == std::nullopt || !updated);
  if (exact_location.at(desired_id) == std::nullopt) {
    std::cout << "Failed to determine exact location for ID: " << desired_id
              << std::endl;
    assert(0);
  }
  std::cout << "Found " << desired_id << " after " << iterations
            << " iterations." << std::endl;
  return *exact_location.at(desired_id);
}

// FIXME: we have to find a calculation tree where every leaf is a known exact
// location Attention, we have derived rules now and one has to make sure that
// * the previous step depends on the next one
// * BUT the next step should not depend on the previous one
//

Point get_exact_location_targeted(
    const std::string_view &desired_id,
    std::map<std::string_view, std::optional<Point>> &exact_location,
    const LocationMap &location_map) {
  std::set<std::string_view> visited;

  std::vector<std::string_view> dependencies_search_order;

  std::deque<std::string_view> queue;
  queue.push_back(desired_id);

  do {
    auto current_id = queue.front();
    queue.pop_front();

    if (auto [it, inserted] = visited.insert(current_id); !inserted) {
      continue;
    }

    auto location_entry_it = location_map.find(current_id);
    if (location_entry_it == location_map.end()) {
      std::cout << "No location entry for current ID: " << current_id
                << std::endl;
      continue;
    }

    // no need to search here
    auto maybe_exact_location = exact_location[current_id];
    if (maybe_exact_location.has_value()) {
      continue;
    }

    dependencies_search_order.push_back(current_id);

    const auto &loc_entry = location_entry_it->second;
    for (const auto &loc : loc_entry) {
      if (loc.type == FROM) {
        queue.push_back(loc.first);
      } else if (loc.type == BETWEEN) {
        queue.push_back(loc.first);
        queue.push_back(loc.second);
      } else if (loc.type == MY_RULE_ON_THE_OTHER_END) {
        queue.push_back(loc.first);
        queue.push_back(loc.second);
      }
    }

  } while (!queue.empty());

  std::cout << "Dependencies search order: ";
  for (const auto &dep : dependencies_search_order) {
    std::cout << dep << " ";
  }
  std::cout << std::endl;

  for (auto it = dependencies_search_order.rbegin();
       it != dependencies_search_order.rend(); ++it) {
    auto dependency = *it;
    auto maybe_dependency_point = exact_location[dependency];
    if (maybe_dependency_point.has_value()) {
      if (dependency == desired_id) {
        return *maybe_dependency_point;
      }
      continue;
    }
    std::cout << "Searching for dependency " << dependency << std::endl;
    auto point = get_exact_location(dependency, exact_location, location_map);
    std::cout << "Result " << dependency << ": (" << point.x << ", " << point.y
              << ")" << std::endl;
    if (dependency == desired_id) {
      return point;
    }
  }

  return *exact_location.at(desired_id);
}

void addLocation(Location loc, LocationMap &location_map) {

  auto it = location_map.find(loc.id);
  if (it == location_map.end()) {
    auto [new_it, inserted] =
        location_map.emplace(loc.id, std::vector<Location>{});
    assert(inserted);
    it = new_it;
  }

  it->second.push_back(loc);
}
} // namespace
int main() {
  ll result0 = 0;
  ll result1 = 0;

  std::vector<Location> current_input(std::begin(input), std::end(input));
  std::sort(current_input.begin(), current_input.end());
  current_input.erase(std::unique(current_input.begin(), current_input.end()),
                      current_input.end());
  std::vector<Location> previous_input;

  std::cout << "SIZE BEFORE DEDUP: " << current_input.size() << std::endl;

  ll iteration = 0;
  do {
    // std::cout << "Iteration: " << iteration << std::endl;
    previous_input = current_input;
    current_input.clear();

    std::map<std::string_view, std::string_view> duplicates;
    for (size_t i = 0; i < std::size(previous_input); ++i) {
      for (size_t j = i + 1; j < std::size(previous_input); ++j) {
        auto &first = previous_input[i];
        auto &second = previous_input[j];
        if (first.type == BETWEEN && second.type == BETWEEN) {
          std::set<std::string_view> points{first.first, first.second};
          if (points.count(second.first) && points.count(second.second)) {
            duplicates[first.id] = second.id;
          }
        }
        if (first.type == FROM && second.type == FROM) {
          if (first.first == second.first && first.x == second.x &&
              first.y == second.y) {
            duplicates[first.id] = second.id;
          }
        }
      }
    }

    for (auto &[id, alias] : duplicates) {
      std::cout << "Duplicate: " << id << " -> " << alias << std::endl;
    }

    auto unalias_id = [&duplicates](std::string_view id) -> std::string_view {
      auto it = duplicates.find(id);
      if (it != duplicates.end()) {
        return it->first;
      }
      return id;
    };

    // unaliased ids
    for (auto &loc : previous_input) {
      loc.id = unalias_id(loc.id);
      loc.first = unalias_id(loc.first);
      loc.second = unalias_id(loc.second);
      current_input.push_back(loc);
    }

    // derived locations
    std::vector<Location> derived_locations;
    for (const auto &loc : current_input) {
      if (loc.type == FROM) {
        Location loc_derived = loc;
        loc_derived.x = -loc.x;
        loc_derived.y = -loc.y;
        std::swap(loc_derived.first, loc_derived.id);
        derived_locations.push_back(loc_derived);
      } else if (loc.type == BETWEEN) {
        {
          auto id = loc.first;
          auto first = loc.id;
          auto second = loc.second;
          Location loc_derived{id,    MY_RULE_ON_THE_OTHER_END, 0, 0, first,
                               second};
          derived_locations.push_back(loc_derived);
        }
        {
          auto id = loc.second;
          auto first = loc.id;
          auto second = loc.first;
          Location loc_derived{id,    MY_RULE_ON_THE_OTHER_END, 0, 0, first,
                               second};
          derived_locations.push_back(loc_derived);
        }
      }
    }

    for (const auto &loc : derived_locations) {
      current_input.push_back(loc);
    }
    iteration++;

    // sort before comparing
    std::sort(current_input.begin(), current_input.end());
    current_input.erase(std::unique(current_input.begin(), current_input.end()),
                        current_input.end());
  } while (current_input != previous_input);

  std::cout << "SIZE AFTER DEDUP: " << current_input.size() << std::endl;

  std::map<std::string_view, std::optional<Point>> exact_location;
  LocationMap location_map;
  for (const auto &loc : current_input) {
    addLocation(loc, location_map);
  }

  for (const auto &[id, locs] : location_map) {
    for (const auto &loc : locs) {
      if (loc.type == IS) {
        exact_location[loc.id] = Point{loc.x, loc.y};
      }
    }
  }

  for (const auto &[id, locs] : location_map) {
    for (const auto &loc : locs) {
      if (loc.type != IS) {
        exact_location.insert({loc.id, std::nullopt});
        if (loc.type == FROM) {
          exact_location.insert({loc.first, std::nullopt});
        } else if (loc.type == BETWEEN) {
          exact_location.insert({loc.first, std::nullopt});
          exact_location.insert({loc.second, std::nullopt});
        }
      }
    }
  }

  Point shovel_point =
      get_exact_location_targeted("SHOVEL", exact_location, location_map);
  std::cout << "SHOVEL: (" << shovel_point.x << ", " << shovel_point.y << ")"
            << std::endl;
  ASSERT_EQ(shovel_point.x, 17147);
  ASSERT_EQ(shovel_point.y, 16737);

  Point x_point =
      get_exact_location_targeted("X", exact_location, location_map);
  std::cout << "X: (" << x_point.x << ", " << x_point.y << ")" << std::endl;

  myprint(result0);
  myprint(result1);
  return 0;
}
