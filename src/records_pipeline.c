#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//#include <libxml/parser.h>
//#include <libxml/xmlschemas.h>
//#include <json-c/json.h>

// Define the student structure
struct Student {
    char name[20];
    char surname[30];
    int stuID;
    char gender;
    char email[100];
    char phone[20];
    char letter_grade[8];
    int midterm;
    int project;
    int final;
    char regularStudent;
    int course_surveyRating;
};

// Determine the endian-ness of the system
int isLittleEndian() {
    unsigned int num = 1;
    return ((unsigned char)&num) == 1;
}

int compareByID(const void *a, const void *b)
{
    return ((struct Student *)a)->stuID - ((struct Student *)b)->stuID;
}

int csvToDat()
{
    FILE *csvFile = fopen("records.csv", "r");
    FILE *binFile = fopen("output_records.dat", "wb");

    if (csvFile == NULL || binFile == NULL) {
        perror("Error opening files");
        return 1;
    }

    char line[256];
    // Skip the first line
    if (fgets(line, sizeof(line), csvFile) == NULL) {
        printf("CSV file is empty.\n");
        fclose(csvFile);
        fclose(binFile);
        return 1;
    }

    while (fgets(line, sizeof(line), csvFile)) {
        struct Student student;
        sscanf(line, "%[^,],%[^,],%d,%c,%[^,],%[^,],%[^,],%d,%d,%d,%c,%d",
               student.name, student.surname, &student.stuID, &student.gender,
               student.email, student.phone, student.letter_grade,
               &student.midterm, &student.project, &student.final,
               &student.regularStudent, &student.course_surveyRating);

        fwrite(&student, sizeof(struct Student), 1, binFile);
    }

    fclose(csvFile);
    fclose(binFile);
    printf("Data successfully saved to students.bin.\n");
    return 0;
}

int datToXml(){
    FILE *binFile = fopen("output_records.dat", "rb");
    FILE *xmlFile = fopen("2020510054_2019510092_2020510110.xml", "w");

    //json parse
    /*FILE *jsonFile = fopen("setupParams.json", "r");
    char buffer[1024];
    fread(buffer, 1024, 1, jsonFile);
    fclose(jsonFile);

    struct json_object *parsed_json;
    struct json_object *dataFileName;
    struct json_object *keyStart;
    struct json_object *keyEnd;
    struct json_object *order;

    parsed_json = json_tokener_parse(buffer);
    json_object_object_get_ex(parsed_json, "dataFileName", &dataFileName);
    json_object_object_get_ex(parsed_json, "keyStart", &keyStart);
    json_object_object_get_ex(parsed_json, "keyEnd", &keyEnd);
    json_object_object_get_ex(parsed_json, "order", &order);
*/

    if (binFile == NULL || xmlFile == NULL)
    {
        perror("Error opening files");
        return 1;
    }

    // Read student records into an array
    struct Student students[100]; // Assuming a maximum of 100 students
    int numStudents = 0;
    while (fread(&students[numStudents], sizeof(struct Student), 1, binFile) == 1)
    {
        numStudents++;
    }

    // Sort students by ID
    qsort(students, numStudents, sizeof(struct Student), compareByID);

    // Determine the endian-ness
    int littleEndian = isLittleEndian();

    // Write XML header
    fprintf(xmlFile, "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n");
    fprintf(xmlFile, "<records>\n");

    // Write each student record as XML
    for (int i = 0; i < numStudents; i++)
    {
        struct Student student = students[i];
        fprintf(xmlFile, "  <row id=\"%d\">\n", i+1);
        fprintf(xmlFile, "    <student_info>\n");
        fprintf(xmlFile, "      <name>%s</name>\n", student.name);
        fprintf(xmlFile, "      <surname>%s</surname>\n", student.surname);
        fprintf(xmlFile, "      <stuID>%d</stuID>\n", student.stuID);
        fprintf(xmlFile, "      <gender>%c</gender>\n", student.gender);
        fprintf(xmlFile, "      <email>%s</email>\n", student.email);
        fprintf(xmlFile, "      <phone>%s</phone>\n", student.phone);
        fprintf(xmlFile, "    </student_info>\n");
        fprintf(xmlFile, "    <grade_info letter_grade=\"%s\">\n", student.letter_grade);
        fprintf(xmlFile, "      <midterm>%d</midterm>\n", student.midterm);
        fprintf(xmlFile, "      <project>%d</project>\n", student.project);
        fprintf(xmlFile, "      <final>%d</final>\n", student.final);
        fprintf(xmlFile, "    </grade_info>\n");
        fprintf(xmlFile, "    <regularStudent>%c</regularStudent>\n", student.regularStudent);
        
        // Write course_surveyRating with appropriate endian-ness
        if (littleEndian)
            fprintf(xmlFile, "    <course_surveyRating littleEndian=\"%08X\" bigEndian=\"%08X\" decimal=\"%d\">%d</course_surveyRating>\n", student.course_surveyRating, student.course_surveyRating, student.course_surveyRating, student.course_surveyRating);
        else
            fprintf(xmlFile, "    <course_surveyRating bigEndian=\"%08X\" littleEndian=\"%08X\" decimal=\"%d\">%d</course_surveyRating>\n", student.course_surveyRating, student.course_surveyRating, student.course_surveyRating, student.course_surveyRating);
        fprintf(xmlFile, "  </row>\n");
    }

    // Write XML footer
    fprintf(xmlFile, "</records>\n");

    fclose(binFile);
    fclose(xmlFile);
    printf("Data successfully saved to students.xml.\n");
    return 0;
}

/*int xmlToXsd(){
char xml_filename[] = "2020510054_2019510092_2020510110.xml"; // XML dosyasının adı

    // XML dosyasını yükle
    xmlDocPtr doc = xmlReadFile(xml_filename, NULL, XML_PARSE_NOBLANKS);
    if (doc == NULL) {
        printf("Failed to parse %s\n", xml_filename);
        return 1;
    }

    // XML Schema için parser oluştur
    xmlSchemaParserCtxtPtr parserCtxt = xmlSchemaNewParserCtxt(xml_filename);
    if (parserCtxt == NULL) {
        printf("Unable to create XML Schema parser context.\n");
        return 1;
    }

    // XML Schema dosyasını oluştur
    xmlSchemaPtr schemaPtr = xmlSchemaParse(parserCtxt);
    if (schemaPtr == NULL) {
        printf("Could not parse XML Schema definition.\n");
        return 1;
    }

    // XML Schema'yı ekrana yazdır
    xmlSchemaDump(stdout, schemaPtr);

    // XML Schema'yı dosyaya yaz
    FILE *output_file = fopen("2020510054_2019510092_2020510110.xsd", "w");
    if (output_file == NULL) {
        printf("Failed to create output file.\n");
        return 1;
    }
    xmlSchemaDump(output_file, schemaPtr);
    fclose(output_file);

    // Bellek temizleme
    xmlSchemaFree(schemaPtr);
    xmlSchemaFreeParserCtxt(parserCtxt);
    xmlFreeDoc(doc);
    xmlCleanupParser();

    printf("XML Schema has been written to 2020510054_2019510092_2020510110.xsd\n");
}*/


int main() {
    csvToDat();
    datToXml();
    return 0;
}