#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <curl/curl.h>
#include <cjson/cJSON.h>

struct Memory {
    char *response;
    size_t size;
};

size_t apiCallback(void *buffer, size_t size, size_t nmemb, void *userp)
{
    size_t totalSize = size *nmemb;
    struct Memory *mem = (struct Memory *)userp;

    char *ptr = realloc(mem->response, mem->size +totalSize + 1);
    if(!ptr){
        perror("Failed to allocate memory in buffer");
        return -1;
    }

    mem->response = ptr;
    memcpy(&(mem->response[mem->size]), (char *)buffer, totalSize);
    mem->size += totalSize;
    mem->response[mem->size] = '\0';

    return totalSize;
}

void parseLocation(const char *in, char *out)
{
    cJSON *data  = cJSON_Parse(in);
    cJSON *city = NULL;
    cJSON *cityNames = NULL;
    cJSON *cityNameEN = NULL;
    cJSON *country = NULL;
    cJSON *countryNames = NULL;
    cJSON *countryNameEN = NULL;
    cJSON *ip = NULL;
    city = cJSON_GetObjectItemCaseSensitive(data, "city");
    cityNames = cJSON_GetObjectItemCaseSensitive(city, "names");
    cityNameEN = cJSON_GetObjectItemCaseSensitive(cityNames, "en");

    country = cJSON_GetObjectItemCaseSensitive(data, "country");
    countryNames = cJSON_GetObjectItemCaseSensitive(country, "names");
    countryNameEN = cJSON_GetObjectItemCaseSensitive(countryNames, "en");

    ip = cJSON_GetObjectItemCaseSensitive(data, "ip");

    sprintf(out, "IP %s is in %s, %s\n", ip->valuestring, cityNameEN->valuestring, countryNameEN->valuestring);
    cJSON_Delete(data);
}

int main(int argc, char **argv)
{
    if(argc != 2){
        fprintf(stderr, "Write file to take API key from\n");
        return 1;
    }
    FILE *fptr;
    fptr = fopen(argv[1], "r");
    if(!fptr){
        perror("Couldn't open file\n");
        return 1;
    }
    char apiKey[256];
    fgets(apiKey, 256, fptr);
    fclose(fptr);

    int len = strlen(apiKey);
    if(apiKey[len-1] == '\n')
        apiKey[len-1] = '\0';

    curl_global_init(CURL_GLOBAL_ALL);
    CURL *curl;
    CURLcode result;
    curl = curl_easy_init();
    if(!curl){
        curl_global_cleanup();
        return 2;
    }
    struct Memory res;

    res.response = (char *)malloc(1);
    res.size = 0;

    const char urlBase[] = "https://api.geoapify.com/v1/ipinfo?&apiKey=";
    char url[512];
    char err[CURL_ERROR_SIZE];
    snprintf(url, sizeof(url), "https://api.geoapify.com/v1/ipinfo?&apiKey=%s", apiKey);

    curl_easy_setopt(curl, CURLOPT_URL, url);

    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, apiCallback);

    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&res);
    curl_easy_setopt(curl, CURLOPT_ERRORBUFFER, err);

    result = curl_easy_perform(curl);
    if(result != CURLE_OK){
        fprintf(stderr, "Failed to reach api\n");
        goto cleanup;
    }

    char *location = (char *)malloc(256 * sizeof(char));

    parseLocation(res.response, location);

    printf("%s", location);

    free(location);

cleanup:
    free(res.response);
    curl_easy_cleanup(curl);
    curl_global_cleanup();
    
    return result;
}