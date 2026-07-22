#include "mongoose.h"
#include <string.h>

typedef struct
{
    int id;
    char name[50];
    char status[10];
    float temperature;
} Device;

Device devices[] =
    {
        {1, "Motor A", "ON", 35.5},
        {2, "Pump B", "OFF", 29.2},
        {3, "Fan C", "ON", 31.8}};

int device_count = 3;

// Send all devices
void get_devices(struct mg_connection *c)
{
    mg_http_reply(c, 200,
                  "Content-Type: application/json\r\n",
                  "["
                  "{\"id\":1,\"name\":\"Motor A\",\"status\":\"ON\",\"temperature\":35.5},"
                  "{\"id\":2,\"name\":\"Pump B\",\"status\":\"OFF\",\"temperature\":29.2},"
                  "{\"id\":3,\"name\":\"Fan C\",\"status\":\"ON\",\"temperature\":31.8}"
                  "]");
}

// Find device
void get_device(struct mg_connection *c, int id)
{
    for (int i = 0; i < device_count; i++)
    {
        if (devices[i].id == id)
        {
            mg_http_reply(c, 200,
                          "Content-Type: application/json\r\n",
                          "{id:%d,name:%s,status:%s,temp:%.2f}",
                          devices[i].id,
                          devices[i].name,
                          devices[i].status,
                          devices[i].temperature);

            return;
        }
    }

    mg_http_reply(c, 404, "", "Device Not Found");
}

// Router
void api_handler(struct mg_connection *c,
                 int ev,
                 void *ev_data)
{

    if (ev == MG_EV_HTTP_MSG)
    {
        struct mg_http_message *hm = ev_data;

        if (mg_match(hm->uri,
                     mg_str("/devices"),
                     NULL))
        {
            get_devices(c);
        }

        else if (mg_match(hm->uri,
                          mg_str("/device/1"),
                          NULL))
        {
            get_device(c, 1);
        }

        else
        {
            mg_http_reply(c, 404, "", "API Not Found");
        }
    }
}

int main()
{

    struct mg_mgr mgr;

    mg_mgr_init(&mgr);

    printf("Server running on port 8000\n");

    mg_http_listen(&mgr,
                   "http://localhost:8000",
                   api_handler,
                   NULL);

    while (1)
    {
        mg_mgr_poll(&mgr, 1000);
    }

    mg_mgr_free(&mgr);

    return 0;
}