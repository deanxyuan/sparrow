//
// Copyright 2022 The Sparrow Authors.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//      https://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.
//

#include "sparrow/date.h"

namespace sparrow {
namespace internal {

int __get_time_zone_info(
    std::function<void(const char *abbreviation, const char *utc, const char *timezone)> callback) {
    callback("ACDT", "UTC+10:30", "Australian Central Daylight Savings Time");
    callback("ACST", "UTC+9:30", "Australian Central Standard Time");
    callback("ACT", "UTC-5", "Acre Time");
    callback("ACWST", "UTC+8:45", "Australian Central Western Standard Time");
    callback("ADT", "UTC-3", "Atlantic Daylight Time");
    callback("AEDT", "UTC+11", "Australian Eastern Daylight Savings Time");
    callback("AEST", "UTC+10", "Australian Eastern Standard Time");
    callback("AFT", "UTC+4:30", "Afghanistan Time");
    callback("AKDT", "UTC-8", "Alaska Daylight Time");
    callback("AKST", "UTC-9", "Alaska Standard Time");
    callback("AMST", "UTC-3", "Amazon Summer Time");
    callback("AMT", "UTC-4", "Amazon Time");
    callback("AMT", "UTC+4", "Armenia Time");
    callback("ART", "UTC-3", "Argentina Time");
    callback("AST", "UTC-4", "Atlantic Standard Time");
    callback("AST", "UTC+3", "Arabia Standard Time");
    callback("AT", "UTC-4/UTC-3", "Atlantic Time");
    callback("AWST", "UTC+8", "Australian Western Standard Time");
    callback("AZOST", "UTC+0", "Azores Summer Time");
    callback("AZOT", "UTC-1", "Azores Standard Time");
    callback("AZT", "UTC+4", "Azerbaijan Time");
    callback("BDT", "UTC+8", "Brunei Time");
    callback("BIT", "UTC-12", "Baker Island Time");
    callback("BNT", "UTC+8", "Brunei Darussalam Time");
    callback("BOT", "UTC-4", "Bolivia Time");
    callback("BRST", "UTC-2", "Brasilia Summer Time");
    callback("BRT", "UTC-3", "Brasilia Time");
    callback("BST", "UTC+1", "British Summer Time");
    callback("BST", "UTC+6", "Bangladesh Standard Time");
    callback("BST", "UTC+11", "Bougainville Standard Time");
    callback("BTT", "UTC+6", "Bhutan Time");
    callback("CAT", "UTC+2", "Central Africa Time");
    callback("CCT", "UTC+6:30", "Cocos Islands Time");
    callback("CDT", "UTC-5", "Central Daylight Time");
    callback("CDT", "UTC-4", "Cuba Daylight Time");
    callback("CEST", "UTC+2", "Central European Summer Time");
    callback("CET", "UTC+1", "Central European Time");
    callback("CHADT", "UTC+13:45", "Chatham Daylight Time");
    callback("CHAST", "UTC+12:45", "Chatham Standard Time");
    callback("CHOST", "UTC+9", "Choibalsan Summer Time");
    callback("CHOT", "UTC+8", "Choibalsan Standard Time");
    callback("CHST", "UTC+10", "Chamorro Standard Time");
    callback("CHUT", "UTC+10", "Chuuk Time");
    callback("CIST", "UTC-8", "Clipperton Island Standard Time");
    callback("CIT", "UTC+8", "Central Indonesia Time");
    callback("CKT", "UTC-10", "Cook Island Time");
    callback("CLST", "UTC-3", "Chile Summer Time");
    callback("CLT", "UTC-4", "Chile Standard Time");
    callback("COST", "UTC-4", "Colombia Summer Time");
    callback("COT", "UTC-5", "Colombia Time");
    callback("CST", "UTC-6", "Central Standard Time");
    callback("CST", "UTC-5", "Cuba Standard Time");
    callback("CST", "UTC+8", "China Standard Time");
    callback("CT", "UTC-6/UTC-5", "Central Time");
    callback("CVT", "UTC-1", "Cape Verde Time");
    callback("CWST", "UTC+8:45", "Central Western Standard Time");
    callback("CXT", "UTC+7", "Christmas Island Time");
    callback("DAVT", "UTC+7", "Davis Time");
    callback("DDUT", "UTC+10", "Dumont d'Urville Time");
    callback("EASST", "UTC-5", "Easter Island Summer Time");
    callback("EAST", "UTC-6", "Easter Island Standard Time");
    callback("EAT", "UTC+3", "East Africa Time");
    callback("ECT", "UTC-5", "Ecuador Time");
    callback("EDT", "UTC-4", "Eastern Daylight Time");
    callback("EEST", "UTC+3", "Eastern European Summer Time");
    callback("EET", "UTC+2", "Eastern European Time");
    callback("EGST", "UTC+0", "Eastern Greenland Summer Time");
    callback("EGT", "UTC-1", "Eastern Greenland Time");
    callback("EIT", "UTC+9", "Eastern Indonesian Time");
    callback("EST", "UTC-5", "Eastern Standard Time");
    callback("ET", "UTC-5/UTC-4", "Eastern Time");
    callback("FET", "UTC+3", "Further-eastern European Time");
    callback("FJT", "UTC+12", "Fiji Time");
    callback("FKST", "UTC-3", "Falkland Islands Summer Time");
    callback("FKT", "UTC-4", "Falkland Islands Time");
    callback("FNT", "UTC-2", "Fernando de Noronha Time");
    callback("GALT", "UTC-6", "Galapagos Time");
    callback("GAMT", "UTC-9", "Gambier Islands");
    callback("GET", "UTC+4", "Georgia Standard Time");
    callback("GFT", "UTC-3", "French Guiana Time");
    callback("GILT", "UTC+12", "Gilbert Island Time");
    callback("GIT", "UTC-9", "Gambier Island Time");
    callback("GMT", "UTC+0", "Greenwich Mean Time");
    callback("GST", "UTC+4", "Gulf Standard Time");
    callback("GST", "UTC-2", "South Georgia Time");
    callback("GYT", "UTC-4", "Guyana Time");
    callback("HADT", "UTC-9", "Hawaii-Aleutian Daylight Time");
    callback("HAST", "UTC-10", "Hawaii-Aleutian Standard Time");
    callback("HKT", "UTC+8", "Hong Kong Time");
    callback("HMT", "UTC+5", "Heard and McDonald Islands Time");
    callback("HOVST", "UTC+8", "Khovd Summer Time");
    callback("HOVT", "UTC+7", "Khovd Standard Time");
    callback("ICT", "UTC+7", "Indochina Time");
    callback("IDT", "UTC+3", "Israel Daylight Time");
    callback("IOT", "UTC+6", "Indian Chagos Time");
    callback("IRDT", "UTC+4:30", "Iran Daylight Time");
    callback("IRKT", "UTC+8", "Irkutsk Time");
    callback("IRST", "UTC+3:30", "Iran Standard Time");
    callback("IST", "UTC+5:30", "Indian Standard Time");
    callback("IST", "UTC+1", "Irish Standard Time");
    callback("IST", "UTC+2", "Israel Standard Time");
    callback("JST", "UTC+9", "Japan Standard Time");
    callback("KGT", "UTC+6", "Kyrgyzstan time");
    callback("KOST", "UTC+11", "Kosrae Time");
    callback("KRAT", "UTC+7", "Krasnoyarsk Time");
    callback("KST", "UTC+9", "Korea Standard Time");
    callback("LHDT", "UTC+11", "Lord Howe Daylight Time");
    callback("LHST", "UTC+10:30", "Lord Howe Standard Time");
    callback("LINT", "UTC+14", "Line Islands Time");
    callback("MAGT", "UTC+11", "Magadan Time");
    callback("MART", "UTC-9:30", "Marquesas Islands Time");
    callback("MAWT", "UTC+5", "Mawson Station Time");
    callback("MDT", "UTC-6", "Mountain Daylight Time");
    callback("MHT", "UTC+12", "Marshall Islands");
    callback("MIST", "UTC+11", "Macquarie Island Station Time");
    callback("MIT", "UTC-9:30", "Marquesas Islands Time");
    callback("MMT", "UTC+6:30", "Myanmar Standard Time");
    callback("MSK", "UTC+3", "Moscow Time");
    callback("MST", "UTC-7", "Mountain Standard Time");
    callback("MST", "UTC+8", "Malaysia Standard Time");
    callback("MT", "UTC-7/UTC-6", "Mountain Time");
    callback("MUT", "UTC+4", "Mauritius Time");
    callback("MVT", "UTC+5", "Maldives Time");
    callback("MYT", "UTC+8", "Malaysia Time");
    callback("NCT", "UTC+11", "New Caledonia Time");
    callback("NDT", "UTC-2:30", "Newfoundland Daylight Time");
    callback("NFT", "UTC+11", "Norfolk Time");
    callback("NPT", "UTC+5:45", "Nepal Time");
    callback("NRT", "UTC+12", "Nauru Time");
    callback("NST", "UTC-3:30", "Newfoundland Standard Time");
    callback("NT", "UTC-3:30", "Newfoundland Time");
    callback("NUT", "UTC-11", "Niue Time");
    callback("NZDT", "UTC+13", "New Zealand Daylight Time");
    callback("NZST", "UTC+12", "New Zealand Standard Time");
    callback("OMST", "UTC+6", "Omsk Time");
    callback("ORAT", "UTC+5", "Oral Time");
    callback("PDT", "UTC-7", "Pacific Daylight Time");
    callback("PET", "UTC-5", "Peru Time");
    callback("PETT", "UTC+12", "Kamchatka Time");
    callback("PGT", "UTC+10", "Papua New Guinea Time");
    callback("PHOT", "UTC+13", "Phoenix Island Time");
    callback("PhST", "UTC+8", "Philippine Standard Time");
    callback("PHT", "UTC+8", "Philippine Time");
    callback("PKT", "UTC+5", "Pakistan Standard Time");
    callback("PMDT", "UTC-2", "Saint Pierre and Miquelon Daylight time");
    callback("PMST", "UTC-3", "Saint Pierre and Miquelon Standard Time");
    callback("PONT", "UTC+11", "Pohnpei Standard Time");
    callback("PST", "UTC-8", "Pacific Standard Time");
    callback("PT", "UTC-8/UTC-7", "Pacific Time");
    callback("PWT", "UTC+9", "Palau Time");
    callback("PYST", "UTC-3", "Paraguay Summer Time");
    callback("PYT", "UTC-4", "Paraguay Time");
    callback("RET", "UTC+4", "Réunion Time");
    callback("ROTT", "UTC-3", "Rothera Research Station Time");
    callback("SAKT", "UTC+11", "Sakhalin Island time");
    callback("SAMT", "UTC+4", "Samara Time");
    callback("SAST", "UTC+2", "South African Standard Time");
    callback("SBT", "UTC+11", "Solomon Islands Time");
    callback("SCT", "UTC+4", "Seychelles Time");
    callback("SGT", "UTC+8", "Singapore Time");
    callback("SLST", "UTC+5:30", "Sri Lanka Standard Time");
    callback("SRET", "UTC+11", "Srednekolymsk Time");
    callback("SRT", "UTC-3", "Suriname Time");
    callback("SST", "UTC-11", "Samoa Standard Time");
    callback("SYOT", "UTC+3", "Showa Station Time");
    callback("TAHT", "UTC-10", "Tahiti Time");
    callback("TFT", "UTC+5", "French Southern and Antarctic Time");
    callback("THA", "UTC+7", "Thailand Standard Time");
    callback("TJT", "UTC+5", "Tajikistan Time");
    callback("TKT", "UTC+13", "Tokelau Time");
    callback("TLT", "UTC+9", "Timor Leste Time");
    callback("TMT", "UTC+5", "Turkmenistan Time");
    callback("TOT", "UTC+13", "Tonga Time");
    callback("TRT", "UTC+3", "Turkey Time");
    callback("TVT", "UTC+12", "Tuvalu Time");
    callback("ULAST", "UTC+9", "Ulaanbaatar Summer Time");
    callback("ULAT", "UTC+8", "Ulaanbaatar Standard Time");
    callback("USZ1", "UTC+2", "Kaliningrad Time");
    callback("UTC", "UTC", "Coordinated Universal Time");
    callback("UYST", "UTC-2", "Uruguay Summer Time");
    callback("UYT", "UTC-3", "Uruguay Standard Time");
    callback("UZT", "UTC+5", "Uzbekistan Time");
    callback("VET", "UTC-4", "Venezuelan Standard Time");
    callback("VLAT", "UTC+10", "Vladivostok Time");
    callback("VOLT", "UTC+4", "Volgograd Time");
    callback("VOST", "UTC+6", "Vostok Station Time");
    callback("VUT", "UTC+11", "Vanuatu Time");
    callback("WAKT", "UTC+12", "Wake Island Time");
    callback("WAST", "UTC+2", "West Africa Summer Time");
    callback("WAT", "UTC+1", "West Africa Time");
    callback("WEST", "UTC+1", "Western European Summer Time");
    callback("WET", "UTC+0", "Western European Time");
    callback("WFT", "UTC+12", "Wallis and Futuna Time");
    callback("WGST", "UTC-3", "West Greenland Time");
    callback("WGST", "UTC-2", "West Greenland Summer Time");
    callback("WIB", "UTC+7", "Western Indonesia Time");
    callback("WIT", "UTC+9", "Eastern Indonesia Time");
    callback("WST", "UTC+8", "Western Standard Time");
    callback("YAKT", "UTC+9", "Yakutsk Time");
    callback("YEKT", "UTC+5", "Yekaterinburg Time");
    return 200;
}
} // namespace internal
} // namespace sparrow
