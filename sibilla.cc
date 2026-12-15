#include <iostream>
#include <fstream>
#include "sibilla.hh"

std::unique_ptr<sibilla> sibilla::me_(nullptr);

sibilla& sibilla::evoke () {
  if (!me_) me_ = std::unique_ptr<sibilla>(new sibilla);

  return *me_;
}

sibilla::sibilla (): desc_() {

  po::options_description link("link options");
  link.add_options()
    ("link-type,l", po::value<std::string>()->default_value("pci"), "link type: usb2 (DT57xx/N67xx, V1718/V3718), pci (A2818/A3818/A5818), usb3 (A4818)")
    ("link-number,L", po::value<int>()->default_value(0), "link number")
    ("node-number,N", po::value<int>()->default_value(0), "node number")
    ("vme-base,V", po::value<u_int32_t>()->default_value(0), "VME base address")
    ("host,H", po::value<std::string>()->default_value(""), "hostname (felib only)")
    ("emulate-hw,E", "emulate the digitizer")
    ;

  po::options_description file("file options");
  file.add_options()
    ("filename,f", po::value<std::string>(), "the output file name")
    ("zip,z", "zip output file")
    ("wav,w", "wav output format")
    ("txt,t", "txt output format")
    ("comment,c", po::value<std::string>(), "comment")
    ("run,r", po::value<int>()->default_value(0), "run number")
    ;

  po::options_description trg("trigger options");
  trg.add_options()
    ("nim,n", "use NIM trigger-in level (default TTL)")
    ("software-trigger,S", "enable software trigger")
    ("events,e", po::value<int>()->default_value(-1), "events to acquire (-1 for infinite)")
    ("duration,Q", po::value<int>()->default_value(-1), "time to acquire in seconds (-1 for infinite)")
    ("gate-width,g", po::value<int>()->default_value(1000), "gate width in samples")
    ("post-trigger,p", po::value<int>()->default_value(50), "post trigger window (0-100)")
    ("overlap-trigger,O", "allow triggers to overlap")
    ("majority,m", po::value<int>()->default_value(1), "set the trigger majority (1...#channels)")
    ;

  po::options_description ch("channels options");
  ch.add_options()
    ("des-mode,d", "des mode")
    ("channel-id,C", po::value<std::vector<int>>()->default_value(std::vector<int>{1}, "{1}"), "enabled channel (zero based, only odd if des-mode is enabled)")
    ("dc-offset,D", po::value<std::vector<int>>()->default_value(std::vector<int>{0xefff}, "{0xefff}"), "channel dc offset: DAC value for 17xx (0x1000 positive, 0xefff negative pulses), percent 0-100 for 27xx")
    ("channel-threshold,T", po::value<std::vector<int>>()->default_value(std::vector<int>{-1}, "{-1}"), "channel threshold for auto-trigger, negative means disabled (value in samples)")
    ("positive-pulse,K", "positive pulse polarity (default is negative)") 
    ("test-pattern,J", "enable test pattern")
    ;

  po::options_description other("other options");
  other.add_options()
    ("help,h", "produce help message")
    ("options,o", po::value<std::string>(), "read from config file")
    ("quiet,q", "do not run the display")
    ("prescale,R", po::value<int>()->default_value(10), "prescale the display")
    ("progress,P", po::value<int>()->default_value(60), "status progress (delay in seconds), negative means disabled");
    ;

  desc_.add(link).add(file).add(trg).add(ch).add(other);
}

void sibilla::parse (int argc, char *argv[]) {
  try {
    po::store(po::parse_command_line(argc, argv, desc_), *this);
    po::notify(*this);
    if (count("options")) {
      std::ifstream f(operator[]("options").as<std::string>());
      if (!f) throw(std::runtime_error("missing options file"));
      po::store(po::parse_config_file(f, desc_), *this);
      po::notify(*this);
    }
  } catch (std::exception& e) {
    if (!count("help")) {
      std::cerr << e.what () << std::endl;
      std::cerr << desc_ << std::endl;
      exit(1);
    }
  }

  if (count("help")) {
    std::cerr << desc_ << std::endl;
    exit (0);
  }
}
