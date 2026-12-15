/************************************************
 * Автор: Мыльников Александр                   *
 * Название: Классы и объекты                   *
 * Вариант: 17                                  *
 ***********************************************/

#include <iostream>
#include <string>

using namespace std;

class Stream {
private:
  string streamTitle;
  string streamerName;
  int viewerCount;
  int streamDuration;

public:
  Stream(string streamName, string userName, int viewerCount, int duration)
    : streamTitle(streamName), streamerName(userName), viewerCount(viewerCount), streamDuration(duration) {
  }

  string getTitle() {
    return streamTitle;
  }

  string getStreamerName() {
    return streamerName;
  }

  int getViewerCount() {
    return viewerCount;
  }

  int getStreamDuration() {
    return streamDuration;
  }

  void increaseViewerCount() {
    ++viewerCount;
  }

  void increaseStreamDuration() {
    ++streamDuration;
  }

  virtual string describe() {
    return streamTitle + ", number of viewers: " + to_string(viewerCount) + ", stream duration: " + to_string(streamDuration) + ", streamer's name: " + streamerName;
  }

  virtual ~Stream() = default;
};

class TournamentStream : public Stream {
private:
  string gameName;
  string tournamentName;

public:
  TournamentStream(string streamName, string userName,
    int viewerCount, int duration,
    string gameName, string tournamentName)
    : Stream(streamName, userName, viewerCount, duration),
    gameName(gameName), tournamentName(tournamentName) {
  }

  string getGameName() {
    return gameName;
  }

  string getTournamentName() {
    return tournamentName;
  }

  string describe() override {
    return "Stream " + getTitle()
      + ", number of viewers: " + to_string(getViewerCount())
      + ", stream duration: " + to_string(getStreamDuration())
      + ", streamer's name: " + getStreamerName()
      + ", tournament name: " + getTournamentName()
      + ", game name: " + getGameName();
  }
};

int main() {
  string streamTitle, streamerName, gameName, tournamentName;
  int viewerCount, streamDuration, additionalViewerCount;

  cout << "Input stream title: ";
  cin >> streamTitle;

  cout << "Input streamer's name: ";
  cin >> streamerName;

  cout << "Input game name: ";
  cin >> gameName;

  cout << "Input tournament name: ";
  cin >> tournamentName;

  cout << "Input viewer count: ";
  cin >> viewerCount;

  cout << "Input stream duration: ";
  cin >> streamDuration;

  TournamentStream stream(streamTitle, streamerName,
    viewerCount, streamDuration, gameName, tournamentName);

  cout << stream.describe() << '\n';

  cout << "Input number of additional viewers: ";
  cin >> additionalViewerCount;

  for (int addedViewer = 0; addedViewer < additionalViewerCount; ++addedViewer) {
    stream.increaseViewerCount();
  }

  cout << '\n' << stream.describe() << '\n';

  return 0;
}