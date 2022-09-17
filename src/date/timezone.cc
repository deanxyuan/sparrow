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

int InitTimeZone(std::function<void(const char *name, const char *location)> callback) {
    callback("ACDT", "Australian Central Daylight Savings Time");
    callback("ACST", "Australian Central Standard Time");
    callback("ACT", "Acre Time");
    callback("ACWST", "Australian Central Western Standard Time");
    callback("ADT", "Atlantic Daylight Time");
    callback("AEDT", "Australian Eastern Daylight Savings Time");
    callback("AEST", "Australian Eastern Standard Time");
    callback("AFT", "Afghanistan Time");
    callback("AKDT", "Alaska Daylight Time");
    callback("AKST", "Alaska Standard Time");
    callback("AMST", "Amazon Summer Time");
    callback("AMT", "Amazon Time");
    callback("AMT", "Armenia Time");
    callback("ART", "Argentina Time");
    callback("AST", "Atlantic Standard Time");
    callback("AST", "Arabia Standard Time");
    callback("AT", "Atlantic Time");
    callback("AWST", "Australian Western Standard Time");
    callback("AZOST", "Azores Summer Time");
    callback("AZOT", "Azores Standard Time");
    callback("AZT", "Azerbaijan Time");
    callback("BDT", "Brunei Time");
    callback("BIT", "Baker Island Time");
    callback("BNT", "Brunei Darussalam Time");
    callback("BOT", "Bolivia Time");
    callback("BRST", "Brasilia Summer Time");
    callback("BRT", "Brasilia Time");
    callback("BST", "British Summer Time");
    callback("BST", "Bangladesh Standard Time");
    callback("BST", "Bougainville Standard Time");
    callback("BTT", "Bhutan Time");
    callback("CAT", "Central Africa Time");
    callback("CCT", "Cocos Islands Time");
    callback("CDT", "Central Daylight Time");
    callback("CDT", "Cuba Daylight Time");
    callback("CEST", "Central European Summer Time");
    callback("CET", "Central European Time");
    callback("CHADT", "Chatham Daylight Time");
    callback("CHAST", "Chatham Standard Time");
    callback("CHOST", "Choibalsan Summer Time");
    callback("CHOT", "Choibalsan Standard Time");
    callback("CHST", "Chamorro Standard Time");
    callback("CHUT", "Chuuk Time");
    callback("CIST", "Clipperton Island Standard Time");
    callback("CIT", "Central Indonesia Time");
    callback("CKT", "Cook Island Time");
    callback("CLST", "Chile Summer Time");
    callback("CLT", "Chile Standard Time");
    callback("COST", "Colombia Summer Time");
    callback("COT", "Colombia Time");
    callback("CST", "Central Standard Time");
    callback("CST", "Cuba Standard Time");
    callback("CST", "China Standard Time");
    callback("CT", "Central Time");
    callback("CVT", "Cape Verde Time");
    callback("CWST", "Central Western Standard Time");
    callback("CXT", "Christmas Island Time");
    callback("DAVT", "Davis Time");
    callback("DDUT", "Dumont d'Urville Time");
    callback("EASST", "Easter Island Summer Time");
    callback("EAST", "Easter Island Standard Time");
    callback("EAT", "East Africa Time");
    callback("ECT", "Ecuador Time");
    callback("EDT", "Eastern Daylight Time");
    callback("EEST", "Eastern European Summer Time");
    callback("EET", "Eastern European Time");
    callback("EGST", "Eastern Greenland Summer Time");
    callback("EGT", "Eastern Greenland Time");
    callback("EIT", "Eastern Indonesian Time");
    callback("EST", "Eastern Standard Time");
    callback("ET", "Eastern Time");
    callback("FET", "Further-eastern European Time");
    callback("FJT", "Fiji Time");
    callback("FKST", "Falkland Islands Summer Time");
    callback("FKT", "Falkland Islands Time");
    callback("FNT", "Fernando de Noronha Time");
    callback("GALT", "Galapagos Time");
    callback("GAMT", "Gambier Islands");
    callback("GET", "Georgia Standard Time");
    callback("GFT", "French Guiana Time");
    callback("GILT", "Gilbert Island Time");
    callback("GIT", "Gambier Island Time");
    callback("GMT", "Greenwich Mean Time");
    callback("GST", "Gulf Standard Time");
    callback("GST", "South Georgia Time");
    callback("GYT", "Guyana Time");
    callback("HADT", "Hawaii-Aleutian Daylight Time");
    callback("HAST", "Hawaii-Aleutian Standard Time");
    callback("HKT", "Hong Kong Time");
    callback("HMT", "Heard and McDonald Islands Time");
    callback("HOVST", "Khovd Summer Time");
    callback("HOVT", "Khovd Standard Time");
    callback("ICT", "Indochina Time");
    callback("IDT", "Israel Daylight Time");
    callback("IOT", "Indian Chagos Time");
    callback("IRDT", "Iran Daylight Time");
    callback("IRKT", "Irkutsk Time");
    callback("IRST", "Iran Standard Time");
    callback("IST", "Indian Standard Time");
    callback("IST", "Irish Standard Time");
    callback("IST", "Israel Standard Time");
    callback("JST", "Japan Standard Time");
    callback("KGT", "Kyrgyzstan time");
    callback("KOST", "Kosrae Time");
    callback("KRAT", "Krasnoyarsk Time");
    callback("KST", "Korea Standard Time");
    callback("LHDT", "Lord Howe Daylight Time");
    callback("LHST", "Lord Howe Standard Time");
    callback("LINT", "Line Islands Time");
    callback("MAGT", "Magadan Time");
    callback("MART", "Marquesas Islands Time");
    callback("MAWT", "Mawson Station Time");
    callback("MDT", "Mountain Daylight Time");
    callback("MHT", "Marshall Islands");
    callback("MIST", "Macquarie Island Station Time");
    callback("MIT", "Marquesas Islands Time");
    callback("MMT", "Myanmar Standard Time");
    callback("MSK", "Moscow Time");
    callback("MST", "Mountain Standard Time");
    callback("MST", "Malaysia Standard Time");
    callback("MT", "Mountain Time");
    callback("MUT", "Mauritius Time");
    callback("MVT", "Maldives Time");
    callback("MYT", "Malaysia Time");
    callback("NCT", "New Caledonia Time");
    callback("NDT", "Newfoundland Daylight Time");
    callback("NFT", "Norfolk Time");
    callback("NPT", "Nepal Time");
    callback("NRT", "Nauru Time");
    callback("NST", "Newfoundland Standard Time");
    callback("NT", "Newfoundland Time");
    callback("NUT", "Niue Time");
    callback("NZDT", "New Zealand Daylight Time");
    callback("NZST", "New Zealand Standard Time");
    callback("OMST", "Omsk Time");
    callback("ORAT", "Oral Time");
    callback("PDT", "Pacific Daylight Time");
    callback("PET", "Peru Time");
    callback("PETT", "Kamchatka Time");
    callback("PGT", "Papua New Guinea Time");
    callback("PHOT", "Phoenix Island Time");
    callback("PhST", "Philippine Standard Time");
    callback("PHT", "Philippine Time");
    callback("PKT", "Pakistan Standard Time");
    callback("PMDT", "Saint Pierre and Miquelon Daylight time");
    callback("PMST", "Saint Pierre and Miquelon Standard Time");
    callback("PONT", "Pohnpei Standard Time");
    callback("PST", "Pacific Standard Time");
    callback("PT", "Pacific Time");
    callback("PWT", "Palau Time");
    callback("PYST", "Paraguay Summer Time");
    callback("PYT", "Paraguay Time");
    callback("RET", "Réunion Time");
    callback("ROTT", "Rothera Research Station Time");
    callback("SAKT", "Sakhalin Island time");
    callback("SAMT", "Samara Time");
    callback("SAST", "South African Standard Time");
    callback("SBT", "Solomon Islands Time");
    callback("SCT", "Seychelles Time");
    callback("SGT", "Singapore Time");
    callback("SLST", "Sri Lanka Standard Time");
    callback("SRET", "Srednekolymsk Time");
    callback("SRT", "Suriname Time");
    callback("SST", "Samoa Standard Time");
    callback("SYOT", "Showa Station Time");
    callback("TAHT", "Tahiti Time");
    callback("TFT", "French Southern and Antarctic Time");
    callback("THA", "Thailand Standard Time");
    callback("TJT", "Tajikistan Time");
    callback("TKT", "Tokelau Time");
    callback("TLT", "Timor Leste Time");
    callback("TMT", "Turkmenistan Time");
    callback("TOT", "Tonga Time");
    callback("TRT", "Turkey Time");
    callback("TVT", "Tuvalu Time");
    callback("ULAST", "Ulaanbaatar Summer Time");
    callback("ULAT", "Ulaanbaatar Standard Time");
    callback("USZ1", "Kaliningrad Time");
    callback("UTC", "Coordinated Universal Time");
    callback("UYST", "Uruguay Summer Time");
    callback("UYT", "Uruguay Standard Time");
    callback("UZT", "Uzbekistan Time");
    callback("VET", "Venezuelan Standard Time");
    callback("VLAT", "Vladivostok Time");
    callback("VOLT", "Volgograd Time");
    callback("VOST", "Vostok Station Time");
    callback("VUT", "Vanuatu Time");
    callback("WAKT", "Wake Island Time");
    callback("WAST", "West Africa Summer Time");
    callback("WAT", "West Africa Time");
    callback("WEST", "Western European Summer Time");
    callback("WET", "Western European Time");
    callback("WFT", "Wallis and Futuna Time");
    callback("WGST", "West Greenland Time");
    callback("WGST", "West Greenland Summer Time");
    callback("WIB", "Western Indonesia Time");
    callback("WIT", "Eastern Indonesia Time");
    callback("WST", "Western Standard Time");
    callback("YAKT", "Yakutsk Time");
    callback("YEKT", "Yekaterinburg Time");
    return 200;
}
} // namespace internal
} // namespace sparrow
