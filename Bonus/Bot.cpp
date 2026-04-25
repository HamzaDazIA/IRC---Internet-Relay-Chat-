#include "Bot.hpp"

int signal_received = 0;

void Bot::signalHandler(int sig)
{
    (void)sig;
    std::cout << "\nSignal received, shutting down bot..." << std::endl;
    exit(0);
}

Bot::Bot()
{
    std::cout << "The Bot is preparing to connect to the server..." << std::endl;
}

Bot::~Bot()
{
    close(this->fd);
    std::cout << "The Bot is disconnecting from the server..." << std::endl;
}

int Bot::getFdBot() const
{
    return this->fd;
}

void Bot::setFdBot(int fd)
{
    this->fd = fd;
}

void Bot::setAutotication(std::string password)
{
    std::string nick = "NICK sal3os\r\n";
    std::string user = "USER bot 0 * : BOT sal3os\r\n";
    password = "PASS " + password;
    if (send(this->fd, password.c_str(), password.length(), 0) < 0)
    {
        throw std::runtime_error("Failed to send password to server.");
    }
    usleep(1000);
    if (send(this->fd, nick.c_str(), nick.length(), 0) < 0)
    {
        throw std::runtime_error("Failed to send NICK command to server.");
    }
    usleep(1000);
    if (send(this->fd, user.c_str(), user.length(), 0) < 0)
    {
        throw std::runtime_error("Failed to send USER command to server.");
    }
    std::cout << "The Bot has sent authentication commands to the server." << std::endl;
}

void Bot::options(std::string msg, std::string sender)
{
    std::vector<std::string> args = Help::split_command(msg);

    if (!args.empty() && args[0] == "JOCK")
    {
        std::string msg = "PRIVMSG " + sender + " :Comming son ...r\n";
        if (send(this->fd, msg.c_str(), msg.length(), 0) < 0)
        {
            throw std::runtime_error("Failed to send JOCK response to server.");
        }
    }
    else if (!args.empty() && args[0] == "MUSICS")
    {
        int index = Help::getRandomNumber(0, this->musics.size() - 1);
        std::string msg = "PRIVMSG " + sender + " :" + this->musics[index] + "\r\n";
        if (send(this->fd, msg.c_str(), msg.length(), 0) < 0)
        {
            throw std::runtime_error("Failed to send MUSICS response to server.");
        }

    }
    else if (!args.empty() && args[0] == "MOVIE")
    {
        int index = Help::getRandomNumber(0, this->movies.size() - 1);
        std::string msg = "PRIVMSG " + sender + " :" + this->movies[index] + "\r\n";
        if (send(this->fd, msg.c_str(), msg.length(), 0) < 0)
        {
            throw std::runtime_error("Failed to send MOVIE response to server.");
        }

    }
    else if (!args.empty() && args[0] == "GAME")
    {
        int index = Help::getRandomNumber(0, this->games.size() - 1);
        std::string msg = "PRIVMSG " + sender + " :" + this->games[index] + "\r\n";
        if (send(this->fd, msg.c_str(), msg.length(), 0) < 0)
        {
            throw std::runtime_error("Failed to send GAME response to server.");
        }
    }
    else if (!args.empty() && args[0] == "HELP")
    {
        std::string helpMsg = "PRIVMSG " + sender + " :Available commands: JOCK, MUSICS, MOVIE, GAME, HELP\r\n";
        if (send(this->fd, helpMsg.c_str(), helpMsg.length(), 0) < 0)
        {
            throw std::runtime_error("Failed to send HELP response to server.");
        }
    }

    else if (!args.empty() && args[0] == "SHUTDOWN")
    {
        std::string exitMsg = "PRIVMSG " + sender + " :Goodbye!\r\n";
        if (send(this->fd, exitMsg.c_str(), exitMsg.length(), 0) < 0)
        {
            throw std::runtime_error("Failed to send EXIT response to server.");
        }
        signal_received = 1;
    }
    else
    {
        std::string unknownCmdMsg = "PRIVMSG " + sender + " :Unknown command. Type HELP for a list of available commands.\r\n";
        if (send(this->fd, unknownCmdMsg.c_str(), unknownCmdMsg.length(), 0) < 0)
        {
            throw std::runtime_error("Failed to send unknown command response to server.");
        }
        return;
    }
}

void removeTowPoints (std::string &message)
{
    size_t pos = message.find(':');
    if (pos != std::string::npos)
    {
        message.erase(pos, 1);
    }
}

void Bot::handelServerMessage(std::string message)
{
    message = Help::trim(message);

    removeTowPoints(message);

    std::vector<std::string> args = Help::split_command(message);
    for(size_t i = 0; i < args.size(); i++)
    {
        std::cout << "Arg " << i << ": " << args[i] << std::endl;
    }
    if (!args.empty())
    {
        if (args.size() > 1 && args[1] == "INVITE" && args[2] == "sal3os")
        {
            std::string join = "JOIN " + args[3] + "\r\n";
            if (send(this->fd, join.c_str(), join.length(), 0) < 0)
            {
                throw std::runtime_error("Failed to send JOIN command to server.");
            }
            std::cout << "The Bot has joined the channel: " << args[3] << std::endl;
            return;
        }

        std::string msg = args.back();
        msg = Help::trim(Help::removetowpoints(msg));

        this->options(msg, args[2]);
    }
}

void Bot::Run(char *serverAddress, short port, std::string password)
{
    this->fd = socket(AF_INET, SOCK_STREAM, 0);
    if (this->fd < 0)
        throw std::runtime_error("Faild get FD socket from socket().");
    struct sockaddr_in addr = {};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, serverAddress, &addr.sin_addr);
    if (connect(this->fd, (sockaddr *)(&addr), sizeof(addr)) < 0)
        throw std::runtime_error("Faild connect to server by using connect().");

    this->setAutotication(password + "\r\n");


    std::string join = "JOIN #general\r\n";
    if (send(this->fd, join.c_str(), join.length(), 0) < 0)
    {
        throw std::runtime_error("Failed to send JOIN command to server.");
    }

    while (true)
    {
        if(signal_received == 1)
        {
            exit(0);
        }
        char buffer[512];
        ssize_t bytesRead = recv(this->fd, buffer, sizeof(buffer) - 1, 0);
        if (bytesRead < 0)
        {
            std::cerr << "Error receiving data from server." << std::endl;
            break;
        }
        else if (bytesRead == 0)
        {
            std::cout << "Server closed the connection." << std::endl;
            break;
        }
        else
        {
            buffer[bytesRead] = '\0';
            std::string msg(buffer);
            std::cout << "Received from server: " << msg << std::endl;
            size_t pos = msg.find("433");
            if (pos != std::string::npos)
            {
                std::cerr << "Nickname is already in use. Please choose a different nickname." << std::endl;
                break;
            }
            
            this->handelServerMessage(msg);
        }
    }
}

void Bot::prepareMOVIE()
{
    this->movies.push_back("The Matrix (1999): A massive classic. What if the world we live in is just a giant computer simulation?");
    this->movies.push_back("Inception (2010): A complex and mind-blowing film by Christopher Nolan, about a team that hacks into people's dreams to steal or plant ideas.");
    this->movies.push_back("The Dark Knight (2008): One of the greatest superhero movies ever made (Batman vs. The Joker), full of action and a deep storyline.");
    this->movies.push_back("Interstellar (2014): An epic space journey searching for a new planet to save humanity. It is scientifically and visually stunning.");
    this->movies.push_back("The Lord of the Rings: The Return of the King");
    this->movies.push_back("The Social Network(2010) : The story of the founding of Facebook, and how simple code turned into an empire.");
    this->movies.push_back("Whiplash(2014) : An incredibly intense movie about a young jazz drummer pushing himself to the absolute limit under a terrifying instructor.The pacing feels like an action movie. ");
    this->movies.push_back("Marriage Story (2019): A beautifully written and heart-wrenching look at a couple going through a divorce.");
    this->movies.push_back("Mad Max: Fury Road (2015): Basically, a two-hour, high-octane car chase across a post-apocalyptic desert. The practical effects and action are unbelievable.");
    this->movies.push_back("Hereditary (2018): A deeply disturbing and masterful horror film about a family dealing with grief and a dark legacy. (Warning: It's very intense!)");
}

void Bot::prepareGAME()
{
    this->games.push_back("The Witcher 3: Wild Hunt (2015) - A sprawling RPG with a rich narrative, deep character development, and a beautifully crafted world to explore.");
    this->games.push_back("Red Dead Redemption 2 (2018) - An epic Western action-adventure game known for its stunning visuals, compelling story, and immersive open world.");
    this->games.push_back("Dark Souls (2011) - A challenging action RPG that has become a cult classic for its punishing difficulty, intricate level design, and deep lore.");
    this->games.push_back("Minecraft (2011) - A sandbox game that allows players to build and explore infinite worlds made of blocks. It's a creative playground for all ages.");
    this->games.push_back("Cyberpunk 2077 (2020) - An open-world RPG set in a dystopian future, known for its ambitious scope and detailed world-building.");
    this->games.push_back("Hades (2020) - A rogue-like dungeon crawler that combines fast-paced combat with a compelling narrative inspired by Greek mythology.");
    this->games.push_back("The Legend of Zelda: Breath of the Wild (2017) - An open-world action-adventure game that redefined the Zelda series with its vast world and innovative gameplay mechanics.");
    this->games.push_back("Among Us (2018) - A multiplayer social deduction game where players work together to complete tasks on a spaceship while trying to identify the impostors among them.");
    this->games.push_back("The Last of Us Part II (2020) - A narrative-driven action-adventure game that explores themes of revenge and redemption in a post-apocalyptic world.");
    this->games.push_back("God of War (2018) - A reboot of the classic series that follows Kratos and his son Atreus on a journey through Norse mythology, known for its emotional storytelling and intense combat.");
    this->games.push_back("Overwatch (2016) - A team-based multiplayer first-person shooter with a diverse cast of characters, each with unique abilities and playstyles.");
}

void Bot::prepareMUSICS()
{
    this->musics.push_back("7ari & Ramoon EP - MC-101(2026) : https://open.spotify.com/album/42okkFu4lgilYfjHOUOtXV");
    this->musics.push_back("Nessyou - ATMSPR(2022) Album : https://open.spotify.com/album/4t6uA3PpFGduR9OiBsyeY7");
    this->musics.push_back("ONZY - MOVETA(2026) Album : https://open.spotify.com/album/7oPdq0spIZzvMv8EoTC7A1");
    this->musics.push_back("Stormy - ICEBERG (2024) Album : https://open.spotify.com/album/3zKwuAbA8kBGjwgGhebvI5");
    this->musics.push_back("Riles - SURVIVALMODE (2025) Album : https://open.spotify.com/album/3ivkFLaaycVJVLSILhaW5U");
    this->musics.push_back("The Weeknd - HurryUp Tomorrow (2025) Album : https://open.spotify.com/album/3OxfaVgvTxUTy7276t7SPU");
    this->musics.push_back("Metro Bommin - HEROES & VILLAINS (2022) Album : https://open.spotify.com/album/5aQFjsRw6rieK5oDNgGRyB");
    this->musics.push_back("Don Bigg  - Talet (2015) Album : https://open.spotify.com/album/6UJWwTfnk0yGdE3haKMjns");
}